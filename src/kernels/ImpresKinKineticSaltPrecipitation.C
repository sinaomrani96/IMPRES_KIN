//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ImpresKinKineticSaltPrecipitation.h"
#include "BrineFluidProperties.h"

#include <algorithm>
#include <cmath>

registerMooseObject("ImpresKinApp", ImpresKinKineticSaltPrecipitation);

InputParameters
ImpresKinKineticSaltPrecipitation::validParams()
{
  InputParameters params = TimeKernel::validParams();
  params.addRequiredParam<UserObjectName>(
      "PorousFlowDictator", "The UserObject that holds the list of PorousFlow variable names.");
  params.addRequiredCoupledVar("xnacl", "Aqueous NaCl mass fraction");
  params.addRequiredCoupledVar("solid_salt",
                               "Immobile solid halite mass per unit bulk porous-medium volume");
  params.addRequiredRangeCheckedParam<Real>(
      "rate_coefficient", "rate_coefficient > 0", "Precipitation rate coefficient, in 1/time");
  params.addRequiredRangeCheckedParam<Real>("dissolution_rate_coefficient",
                                            "dissolution_rate_coefficient > 0",
                                            "Dissolution rate coefficient, in 1/time");
  params.addRangeCheckedParam<Real>("solubility",
                                    0.0,
                                    "solubility >= 0 & solubility < 1",
                                    "Constant halite solubility mass fraction");
  params.addParam<UserObjectName>(
      "brine_fp", "BrineFluidProperties object used to compute halite solubility from temperature");
  params.addParam<unsigned int>("liquid_phase", 0, "Aqueous phase index");
  params.addParam<Real>(
      "source_sign",
      -1.0,
      "Use -1 for a sink in the dissolved-salt equation and 1 for a source in the solid-salt "
      "equation");
  MooseEnum unit_choice("Kelvin=0 Celsius=1", "Kelvin");
  params.addParam<MooseEnum>(
      "temperature_unit", unit_choice, "The unit of the temperature variable");
  params.addClassDescription(
      "Reversible kinetic halite precipitation and dissolution source or sink");
  return params;
}

ImpresKinKineticSaltPrecipitation::ImpresKinKineticSaltPrecipitation(
    const InputParameters & parameters)
  : TimeKernel(parameters),
    _dictator(getUserObject<PorousFlowDictator>("PorousFlowDictator")),
    _liquid_phase(getParam<unsigned int>("liquid_phase")),
    _rate_coefficient(getParam<Real>("rate_coefficient")),
    _dissolution_rate_coefficient(getParam<Real>("dissolution_rate_coefficient")),
    _constant_solubility(getParam<Real>("solubility")),
    _use_eos_solubility(isParamValid("brine_fp")),
    _brine_fp(_use_eos_solubility ? &getUserObject<BrineFluidProperties>("brine_fp") : nullptr),
    _source_sign(getParam<Real>("source_sign")),
    _t_c2k(getParam<MooseEnum>("temperature_unit") == 0 ? 0.0 : 273.15),
    _porosity_old(getMaterialPropertyOld<Real>("PorousFlow_porosity_nodal")),
    _saturation(getMaterialProperty<std::vector<Real>>("PorousFlow_saturation_nodal")),
    _dsaturation_dvar(
        getMaterialProperty<std::vector<std::vector<Real>>>("dPorousFlow_saturation_nodal_dvar")),
    _density(getMaterialProperty<std::vector<Real>>("PorousFlow_fluid_phase_density_nodal")),
    _ddensity_dvar(getMaterialProperty<std::vector<std::vector<Real>>>(
        "dPorousFlow_fluid_phase_density_nodal_dvar")),
    _temperature(getMaterialProperty<Real>("PorousFlow_temperature_nodal")),
    _dtemperature_dvar(
        getMaterialProperty<std::vector<Real>>("dPorousFlow_temperature_nodal_dvar")),
    _is_xnacl_nodal(getFieldVar("xnacl", 0)->isNodal()),
    _xnacl(_is_xnacl_nodal ? coupledDofValues("xnacl") : coupledValue("xnacl")),
    _xnacl_varnum(coupled("xnacl")),
    _xnacl_is_porflow_var(_dictator.isPorousFlowVariable(_xnacl_varnum)),
    _xvar(_xnacl_is_porflow_var ? _dictator.porousFlowVariableNum(_xnacl_varnum) : 0),
    _is_solid_salt_nodal(getFieldVar("solid_salt", 0)->isNodal()),
    _solid_salt(_is_solid_salt_nodal ? coupledDofValues("solid_salt") : coupledValue("solid_salt")),
    _solid_salt_varnum(coupled("solid_salt"))
{
  if (_liquid_phase >= _dictator.numPhases())
    paramError("liquid_phase", "The liquid phase index must be less than the number of phases");

  if (!_xnacl_is_porflow_var)
    paramError("xnacl", "xnacl must be listed as a PorousFlow variable in PorousFlowDictator");

  if (_dictator.isPorousFlowVariable(_solid_salt_varnum))
    paramError("solid_salt", "solid_salt must not be listed as a PorousFlow variable");

  if (!_use_eos_solubility && _constant_solubility <= 0.0)
    paramError("solubility", "Provide either a positive constant solubility or brine_fp");

  if (_source_sign != -1.0 && _source_sign != 1.0)
    paramError("source_sign", "source_sign must be either -1 or 1");
}

Real
ImpresKinKineticSaltPrecipitation::computeQpResidual()
{
  return -_source_sign * _test[_i][_qp] * netTransfer();
}

Real
ImpresKinKineticSaltPrecipitation::computeQpJacobian()
{
  if (_dictator.isPorousFlowVariable(_var.number()))
    return computeQpJac(_dictator.porousFlowVariableNum(_var.number()));

  if (_var.number() == _solid_salt_varnum)
    return computeQpSolidSaltJac();

  return 0.0;
}

Real
ImpresKinKineticSaltPrecipitation::computeQpOffDiagJacobian(unsigned int jvar)
{
  if (_dictator.isPorousFlowVariable(jvar))
    return computeQpJac(_dictator.porousFlowVariableNum(jvar));

  if (jvar == _solid_salt_varnum)
    return computeQpSolidSaltJac();

  return 0.0;
}

Real
ImpresKinKineticSaltPrecipitation::computeQpJac(unsigned int pvar) const
{
  if (_i != _j)
    return 0.0;

  const Real x = xnacl();
  const Real x_solubility = solubility();
  const Real supersaturation = x - x_solubility;
  const Real undersaturation = 1.0 - x / x_solubility;
  const Real dx = pvar == _xvar ? 1.0 : 0.0;
  const Real dsolubility = dSolubilityDTemperature() * _dtemperature_dvar[_i][pvar];

  Real dprecipitation_rate = 0.0;

  if (supersaturation > 0.0)
    dprecipitation_rate = _rate_coefficient * (dx - dsolubility);

  const Real storage = _saturation[_i][_liquid_phase] * _density[_i][_liquid_phase];
  const Real dstorage = _dsaturation_dvar[_i][_liquid_phase][pvar] * _density[_i][_liquid_phase] +
                        _saturation[_i][_liquid_phase] * _ddensity_dvar[_i][_liquid_phase][pvar];

  const Real dprecipitation =
      _porosity_old[_i] * (dstorage * precipitationRate() + storage * dprecipitation_rate);

  Real ddissolution = 0.0;
  if (undersaturation > 0.0 && solidSalt() > 0.0)
  {
    const Real dundersaturation =
        -dx / x_solubility + x * dsolubility / (x_solubility * x_solubility);
    ddissolution = _dissolution_rate_coefficient * solidSalt() *
                   (_dsaturation_dvar[_i][_liquid_phase][pvar] * undersaturation +
                    _saturation[_i][_liquid_phase] * dundersaturation);
  }

  return -_source_sign * _test[_i][_qp] * (dprecipitation - ddissolution);
}

Real
ImpresKinKineticSaltPrecipitation::computeQpSolidSaltJac() const
{
  // At the active nonnegative bound, use the right derivative seen by admissible perturbations.
  if (_i != _j || solidSalt() < 0.0)
    return 0.0;

  const Real undersaturation = 1.0 - xnacl() / solubility();
  if (undersaturation <= 0.0)
    return 0.0;

  const Real ddissolution_dsolid =
      _dissolution_rate_coefficient * _saturation[_i][_liquid_phase] * undersaturation;
  return _source_sign * _test[_i][_qp] * ddissolution_dsolid;
}

Real
ImpresKinKineticSaltPrecipitation::xnacl() const
{
  return _is_xnacl_nodal ? _xnacl[_i] : _xnacl[_qp];
}

Real
ImpresKinKineticSaltPrecipitation::solidSalt() const
{
  return _is_solid_salt_nodal ? _solid_salt[_i] : _solid_salt[_qp];
}

Real
ImpresKinKineticSaltPrecipitation::solubility() const
{
  if (_use_eos_solubility)
    return _brine_fp->haliteSolubility(_temperature[_i] + _t_c2k);

  return _constant_solubility;
}

Real
ImpresKinKineticSaltPrecipitation::dSolubilityDTemperature() const
{
  if (!_use_eos_solubility)
    return 0.0;

  const Real temperature = _temperature[_i] + _t_c2k;
  const Real dtemperature = 1.0e-6 * std::max(std::abs(temperature), 1.0);
  return (_brine_fp->haliteSolubility(temperature + dtemperature) -
          _brine_fp->haliteSolubility(temperature - dtemperature)) /
         (2.0 * dtemperature);
}

Real
ImpresKinKineticSaltPrecipitation::precipitationRate() const
{
  return _rate_coefficient * std::max(xnacl() - solubility(), 0.0);
}

Real
ImpresKinKineticSaltPrecipitation::dissolutionRate() const
{
  const Real undersaturation = 1.0 - xnacl() / solubility();
  return _dissolution_rate_coefficient * std::max(solidSalt(), 0.0) *
         _saturation[_i][_liquid_phase] * std::max(undersaturation, 0.0);
}

Real
ImpresKinKineticSaltPrecipitation::netTransfer() const
{
  const Real precipitation = _porosity_old[_i] * _saturation[_i][_liquid_phase] *
                             _density[_i][_liquid_phase] * precipitationRate();
  return precipitation - dissolutionRate();
  // return precipitation;
}
