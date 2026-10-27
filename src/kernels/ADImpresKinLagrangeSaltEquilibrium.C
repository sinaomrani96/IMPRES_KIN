//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ADImpresKinLagrangeSaltEquilibrium.h"
#include "BrineFluidProperties.h"

registerADMooseObject("ImpresKinApp", ADImpresKinLagrangeSaltEquilibrium);

InputParameters
ADImpresKinLagrangeSaltEquilibrium::validParams()
{
  InputParameters params = ADKernel::validParams();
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
      "AD instantaneous conservative salt precipitation and dissolution complementarity equation");
  return params;
}

ADImpresKinLagrangeSaltEquilibrium::ADImpresKinLagrangeSaltEquilibrium(
    const InputParameters & parameters)
  : ADKernel(parameters),
    _dictator(getUserObject<PorousFlowDictator>("PorousFlowDictator")),
    _constant_solubility(getParam<Real>("solubility")),
    _use_eos_solubility(isParamValid("brine_fp")),
    _brine_fp(_use_eos_solubility ? &getUserObject<BrineFluidProperties>("brine_fp") : nullptr),
    _t_c2k(getParam<MooseEnum>("temperature_unit") == 0 ? 0.0 : 273.15),
    _temperature(getADMaterialProperty<Real>("PorousFlow_temperature_nodal")),
    _xnacl(adCoupledValue("xnacl")),
    _xnacl_varnum(coupled("xnacl")),
    _solid_salt(adCoupledValue("solid_salt")),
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

ADReal
ADImpresKinLagrangeSaltEquilibrium::solubility() const
{
  return _use_eos_solubility ? _brine_fp->haliteSolubility(_temperature[_i] + _t_c2k)
                             : ADReal(_constant_solubility);
}

ADReal
ADImpresKinLagrangeSaltEquilibrium::computeQpResidual()
{
  const ADReal a = _solid_salt[_qp] / _solid_scale;
  const ADReal b = (solubility() - _xnacl[_qp]) / _mass_fraction_scale;
  using std::sqrt;
  const ADReal root = sqrt(a * a + b * b + _smoothing * _smoothing);
  return _test[_i][_qp] * (root - a - b);
}
