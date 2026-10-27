//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, see LICENSE for details

#include "ImpresKinLagrangeSaltEquilibrium.h"
#include "BrineFluidProperties.h"

#include <algorithm>
#include <cmath>

registerMooseObject("ImpresKinApp", ImpresKinLagrangeSaltEquilibrium);

InputParameters
ImpresKinLagrangeSaltEquilibrium::validParams()
{
  InputParameters params = Kernel::validParams();
  params.addRequiredParam<UserObjectName>(
      "PorousFlowDictator", "The UserObject that holds the list of PorousFlow variable names.");
  params.addRequiredCoupledVar("xnacl", "Aqueous NaCl mass fraction");
  params.addRequiredCoupledVar("solid_salt",
                               "Immobile solid halite mass per unit bulk porous-medium volume");
  params.addRangeCheckedParam<Real>("solubility",
                                    0.0,
                                    "solubility >= 0 & solubility < 1",
                                    "Constant halite solubility mass fraction");
  params.addParam<UserObjectName>(
      "brine_fp", "BrineFluidProperties object used to compute halite solubility from temperature");
  MooseEnum unit_choice("Kelvin=0 Celsius=1", "Kelvin");
  params.addParam<MooseEnum>(
      "temperature_unit", unit_choice, "The unit of the PorousFlow temperature");
  params.addRangeCheckedParam<Real>(
      "solid_scale", 1.0, "solid_scale > 0", "Scale used to nondimensionalize solid_salt");
  params.addRangeCheckedParam<Real>("mass_fraction_scale",
                                    1.0,
                                    "mass_fraction_scale > 0",
                                    "Scale used to nondimensionalize the saturation deficit");
  params.addRangeCheckedParam<Real>(
      "smoothing",
      0.0,
      "smoothing >= 0",
      "Fischer-Burmeister smoothing; zero gives exact instantaneous equilibrium");
  params.addClassDescription(
      "Enforces instantaneous conservative precipitation and dissolution with a semismooth "
      "complementarity equation");
  return params;
}

ImpresKinLagrangeSaltEquilibrium::ImpresKinLagrangeSaltEquilibrium(
    const InputParameters & parameters)
  : Kernel(parameters),
    _dictator(getUserObject<PorousFlowDictator>("PorousFlowDictator")),
    _constant_solubility(getParam<Real>("solubility")),
    _use_eos_solubility(isParamValid("brine_fp")),
    _brine_fp(_use_eos_solubility ? &getUserObject<BrineFluidProperties>("brine_fp") : nullptr),
    _t_c2k(getParam<MooseEnum>("temperature_unit") == 0 ? 0.0 : 273.15),
    _temperature(getMaterialProperty<Real>("PorousFlow_temperature_nodal")),
    _dtemperature_dvar(
        getMaterialProperty<std::vector<Real>>("dPorousFlow_temperature_nodal_dvar")),
    _xnacl(coupledValue("xnacl")),
    _xnacl_varnum(coupled("xnacl")),
    _solid_salt(coupledValue("solid_salt")),
    _solid_salt_varnum(coupled("solid_salt")),
    _solid_scale(getParam<Real>("solid_scale")),
    _mass_fraction_scale(getParam<Real>("mass_fraction_scale")),
    _smoothing(getParam<Real>("smoothing"))
{
  if (!_dictator.isPorousFlowVariable(_xnacl_varnum))
    paramError("xnacl", "xnacl must be listed as a PorousFlow variable in PorousFlowDictator");

  if (_dictator.isPorousFlowVariable(_solid_salt_varnum))
    paramError("solid_salt", "solid_salt must not be listed as a PorousFlow variable");

  if (!_use_eos_solubility && _constant_solubility <= 0.0)
    paramError("solubility", "Provide either a positive constant solubility or brine_fp");
}

Real
ImpresKinLagrangeSaltEquilibrium::solubility() const
{
  if (_use_eos_solubility)
    return _brine_fp->haliteSolubility(_temperature[_i] + _t_c2k);

  return _constant_solubility;
}

Real
ImpresKinLagrangeSaltEquilibrium::dSolubilityDTemperature() const
{
  if (!_use_eos_solubility)
    return 0.0;

  const Real temperature = _temperature[_i] + _t_c2k;
  const Real dtemperature = 1.0e-6 * std::max(std::abs(temperature), 1.0);
  return (_brine_fp->haliteSolubility(temperature + dtemperature) -
          _brine_fp->haliteSolubility(temperature - dtemperature)) /
         (2.0 * dtemperature);
}

void
ImpresKinLagrangeSaltEquilibrium::fischerBurmeister(Real & value,
                                                    Real & derivative_a,
                                                    Real & derivative_b) const
{
  const Real a = _solid_salt[_qp] / _solid_scale;
  const Real b = (solubility() - _xnacl[_qp]) / _mass_fraction_scale;
  const Real root = std::sqrt(a * a + b * b + _smoothing * _smoothing);

  value = root - a - b;

  if (root > 0.0)
  {
    derivative_a = a / root - 1.0;
    derivative_b = b / root - 1.0;
  }
  else
  {
    derivative_a = -1.0;
    derivative_b = -1.0;
  }
}

Real
ImpresKinLagrangeSaltEquilibrium::computeQpResidual()
{
  Real value;
  Real derivative_a;
  Real derivative_b;
  fischerBurmeister(value, derivative_a, derivative_b);
  return _test[_i][_qp] * value;
}

Real
ImpresKinLagrangeSaltEquilibrium::computeQpJacobian()
{
  return 0.0;
}

Real
ImpresKinLagrangeSaltEquilibrium::computeQpOffDiagJacobian(unsigned int jvar)
{
  Real value;
  Real derivative_a;
  Real derivative_b;
  fischerBurmeister(value, derivative_a, derivative_b);

  Real da_dvar = 0.0;
  Real db_dvar = 0.0;

  if (jvar == _solid_salt_varnum)
    da_dvar += _phi[_j][_qp] / _solid_scale;

  if (jvar == _xnacl_varnum)
    db_dvar -= _phi[_j][_qp] / _mass_fraction_scale;

  if (!_dictator.notPorousFlowVariable(jvar) && _i == _j)
  {
    const unsigned int pvar = _dictator.porousFlowVariableNum(jvar);
    db_dvar += dSolubilityDTemperature() * _dtemperature_dvar[_i][pvar] / _mass_fraction_scale;
  }

  return _test[_i][_qp] * (derivative_a * da_dvar + derivative_b * db_dvar);
}
