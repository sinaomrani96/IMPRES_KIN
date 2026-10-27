//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity.h"
#include "BrineFluidProperties.h"

#include <algorithm>
#include <cmath>

registerMooseObject("ImpresKinApp", ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity);

InputParameters
ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::validParams()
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
  params.addRangeCheckedParam<Real>(
      "mass_fraction_smoothing_width",
      1.0e-5,
      "mass_fraction_smoothing_width > 0",
      "Width in NaCl mass fraction over which precipitation and dissolution are activated");
  params.addRangeCheckedParam<Real>(
      "solid_salt_smoothing_width",
      1.0e-6,
      "solid_salt_smoothing_width > 0",
      "Width in solid-salt mass per bulk volume over which solid availability is activated");
  params.addClassDescription(
      "Smooth kinetic salt precipitation using current porosity and a fully coupled solid-salt "
      "PorousFlow variable");
  return params;
}

ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::
    ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity(const InputParameters & parameters)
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
    _mass_fraction_smoothing_width(getParam<Real>("mass_fraction_smoothing_width")),
    _solid_salt_smoothing_width(getParam<Real>("solid_salt_smoothing_width")),
    _current_porosity(getMaterialProperty<Real>("PorousFlow_porosity_nodal")),
    _dcurrent_porosity_dvar(
        getMaterialProperty<std::vector<Real>>("dPorousFlow_porosity_nodal_dvar")),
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
    _xvar(_dictator.isPorousFlowVariable(coupled("xnacl"))
              ? _dictator.porousFlowVariableNum(coupled("xnacl"))
              : 0),
    _is_solid_salt_nodal(getFieldVar("solid_salt", 0)->isNodal()),
    _solid_salt(_is_solid_salt_nodal ? coupledDofValues("solid_salt") : coupledValue("solid_salt")),
    _solid_salt_pvar(_dictator.isPorousFlowVariable(coupled("solid_salt"))
                         ? _dictator.porousFlowVariableNum(coupled("solid_salt"))
                         : 0)
{
  if (_liquid_phase >= _dictator.numPhases())
    paramError("liquid_phase", "The liquid phase index must be less than the number of phases");

  if (!_dictator.isPorousFlowVariable(coupled("xnacl")))
    paramError("xnacl", "xnacl must be listed as a PorousFlow variable");

  if (!_dictator.isPorousFlowVariable(coupled("solid_salt")))
    paramError("solid_salt", "solid_salt must be listed as a PorousFlow variable");

  if (!_use_eos_solubility && _constant_solubility <= 0.0)
    paramError("solubility", "Provide either a positive constant solubility or brine_fp");

  if (_source_sign != -1.0 && _source_sign != 1.0)
    paramError("source_sign", "source_sign must be either -1 or 1");
}

Real
ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::computeQpResidual()
{
  return -_source_sign * _test[_i][_qp] * netTransfer();
}

Real
ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::computeQpJacobian()
{
  if (_dictator.notPorousFlowVariable(_var.number()))
    return 0.0;

  return computeQpCoupledJac(_dictator.porousFlowVariableNum(_var.number()));
}

Real
ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::computeQpOffDiagJacobian(unsigned int jvar)
{
  if (_dictator.notPorousFlowVariable(jvar))
    return 0.0;

  return computeQpCoupledJac(_dictator.porousFlowVariableNum(jvar));
}

Real
ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::xnacl() const
{
  return _is_xnacl_nodal ? _xnacl[_i] : _xnacl[_qp];
}

Real
ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::solidSalt() const
{
  return _is_solid_salt_nodal ? _solid_salt[_i] : _solid_salt[_qp];
}

Real
ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::solubility() const
{
  if (_use_eos_solubility)
    return _brine_fp->haliteSolubility(_temperature[_i] + _t_c2k);

  return _constant_solubility;
}

Real
ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::dSolubilityDTemperature() const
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
ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::smoothPositive(Real value, Real width) const
{
  if (value <= 0.0)
    return 0.0;
  if (value >= width)
    return value;

  const Real scaled = value / width;
  return width * scaled * scaled * (2.0 - scaled);
}

Real
ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::dSmoothPositive(Real value,
                                                                        Real width) const
{
  if (value <= 0.0)
    return 0.0;
  if (value >= width)
    return 1.0;

  const Real scaled = value / width;
  return scaled * (4.0 - 3.0 * scaled);
}

Real
ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::precipitationRate() const
{
  return _rate_coefficient * smoothPositive(xnacl() - solubility(), _mass_fraction_smoothing_width);
}

Real
ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::dissolutionRate() const
{
  const Real x_solubility = solubility();
  const Real smoothed_undersaturation =
      smoothPositive(x_solubility - xnacl(), _mass_fraction_smoothing_width) / x_solubility;
  return _dissolution_rate_coefficient * smoothPositive(solidSalt(), _solid_salt_smoothing_width) *
         _saturation[_i][_liquid_phase] * smoothed_undersaturation;
}

Real
ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::netTransfer() const
{
  const Real precipitation = _current_porosity[_i] * _saturation[_i][_liquid_phase] *
                             _density[_i][_liquid_phase] * precipitationRate();
  return precipitation - dissolutionRate();
}

Real
ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::computeQpCoupledJac(unsigned int pvar) const
{
  if (_i != _j)
    return 0.0;

  const Real x = xnacl();
  const Real x_solubility = solubility();
  const Real supersaturation = x - x_solubility;
  const Real undersaturation_numerator = -supersaturation;
  const Real dx = pvar == _xvar ? 1.0 : 0.0;
  const Real dsolid = pvar == _solid_salt_pvar ? 1.0 : 0.0;
  const Real dsolubility = dSolubilityDTemperature() * _dtemperature_dvar[_i][pvar];
  const Real dsupersaturation = dx - dsolubility;

  const Real precipitation_rate =
      _rate_coefficient * smoothPositive(supersaturation, _mass_fraction_smoothing_width);
  const Real dprecipitation_rate =
      _rate_coefficient * dSmoothPositive(supersaturation, _mass_fraction_smoothing_width) *
      dsupersaturation;

  const Real saturation = _saturation[_i][_liquid_phase];
  const Real density = _density[_i][_liquid_phase];
  const Real storage = saturation * density;
  const Real dstorage = _dsaturation_dvar[_i][_liquid_phase][pvar] * density +
                        saturation * _ddensity_dvar[_i][_liquid_phase][pvar];

  const Real dprecipitation =
      _dcurrent_porosity_dvar[_i][pvar] * storage * precipitation_rate +
      _current_porosity[_i] * (dstorage * precipitation_rate + storage * dprecipitation_rate);

  const Real smoothed_undersaturation_numerator =
      smoothPositive(undersaturation_numerator, _mass_fraction_smoothing_width);
  const Real smoothed_undersaturation = smoothed_undersaturation_numerator / x_solubility;
  const Real dsmoothed_undersaturation =
      dSmoothPositive(undersaturation_numerator, _mass_fraction_smoothing_width) *
          (-dsupersaturation) / x_solubility -
      smoothed_undersaturation_numerator * dsolubility / (x_solubility * x_solubility);
  const Real available_solid = smoothPositive(solidSalt(), _solid_salt_smoothing_width);
  const Real davailable_solid = dSmoothPositive(solidSalt(), _solid_salt_smoothing_width) * dsolid;
  const Real ddissolution =
      _dissolution_rate_coefficient *
      (davailable_solid * saturation * smoothed_undersaturation +
       available_solid * (_dsaturation_dvar[_i][_liquid_phase][pvar] * smoothed_undersaturation +
                          saturation * dsmoothed_undersaturation));

  return -_source_sign * _test[_i][_qp] * (dprecipitation - ddissolution);
}
