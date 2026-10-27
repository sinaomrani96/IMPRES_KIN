//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity.h"

registerMooseObject("ImpresKinApp", ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity);

InputParameters
ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::validParams()
{
  InputParameters params = ImpresKinKineticSaltPrecipitationCurrentPorosity::validParams();
  params.addRangeCheckedParam<Real>(
      "mass_fraction_smoothing_width",
      1.0e-5,
      "mass_fraction_smoothing_width > 0",
      "Width in NaCl mass fraction over which precipitation and dissolution activation is "
      "smoothed");
  params.addRangeCheckedParam<Real>(
      "solid_salt_smoothing_width",
      1.0e-6,
      "solid_salt_smoothing_width > 0",
      "Width in solid-salt mass per bulk volume over which solid availability is smoothed");
  params.addParam<Real>(
      "current_porosity_solid_salt_derivative",
      0.0,
      "Derivative of current porosity with respect to solid-salt mass per bulk volume. For "
      "porosity reduced by solid_salt / halite_density with unit weight, use "
      "-1 / halite_density");
  params.addClassDescription(
      "Reversible kinetic halite precipitation and dissolution with C1-smoothed activation "
      "switches and current porosity");
  return params;
}

ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::
    ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity(const InputParameters & parameters)
  : ImpresKinKineticSaltPrecipitationCurrentPorosity(parameters),
    _mass_fraction_smoothing_width(getParam<Real>("mass_fraction_smoothing_width")),
    _solid_salt_smoothing_width(getParam<Real>("solid_salt_smoothing_width")),
    _dcurrent_porosity_dsolid_salt(getParam<Real>("current_porosity_solid_salt_derivative"))
{
}

Real
ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::computeQpResidual()
{
  return -_source_sign * _test[_i][_qp] * smoothNetTransfer();
}

Real
ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::computeQpJacobian()
{
  if (_dictator.isPorousFlowVariable(_var.number()))
    return computeQpSmoothJac(_dictator.porousFlowVariableNum(_var.number()));

  if (_var.number() == _solid_salt_varnum)
    return computeQpSmoothSolidSaltJac();

  return 0.0;
}

Real
ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::computeQpOffDiagJacobian(unsigned int jvar)
{
  if (_dictator.isPorousFlowVariable(jvar))
    return computeQpSmoothJac(_dictator.porousFlowVariableNum(jvar));

  if (jvar == _solid_salt_varnum)
    return computeQpSmoothSolidSaltJac();

  return 0.0;
}

Real
ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::smoothPositive(Real value, Real width) const
{
  if (value <= 0.0)
    return 0.0;
  if (value >= width)
    return value;

  const Real scaled = value / width;
  return width * scaled * scaled * (2.0 - scaled);
}

Real
ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::dSmoothPositive(Real value,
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
ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::smoothPrecipitationRate() const
{
  return _rate_coefficient * smoothPositive(xnacl() - solubility(), _mass_fraction_smoothing_width);
}

Real
ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::smoothDissolutionRate() const
{
  const Real x_solubility = solubility();
  const Real smoothed_undersaturation =
      smoothPositive(x_solubility - xnacl(), _mass_fraction_smoothing_width) / x_solubility;
  return _dissolution_rate_coefficient * smoothPositive(solidSalt(), _solid_salt_smoothing_width) *
         _saturation[_i][_liquid_phase] * smoothed_undersaturation;
}

Real
ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::smoothNetTransfer() const
{
  const Real precipitation = _current_porosity[_i] * _saturation[_i][_liquid_phase] *
                             _density[_i][_liquid_phase] * smoothPrecipitationRate();
  return precipitation - smoothDissolutionRate();
}

Real
ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::computeQpSmoothJac(unsigned int pvar) const
{
  if (_i != _j)
    return 0.0;

  const Real x = xnacl();
  const Real x_solubility = solubility();
  const Real supersaturation = x - x_solubility;
  const Real undersaturation_numerator = -supersaturation;
  const Real dx = pvar == _xvar ? 1.0 : 0.0;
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
  const Real ddissolution = _dissolution_rate_coefficient * available_solid *
                            (_dsaturation_dvar[_i][_liquid_phase][pvar] * smoothed_undersaturation +
                             saturation * dsmoothed_undersaturation);

  return -_source_sign * _test[_i][_qp] * (dprecipitation - ddissolution);
}

Real
ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::computeQpSmoothSolidSaltJac() const
{
  if (_i != _j)
    return 0.0;

  const Real x_solubility = solubility();
  const Real smoothed_undersaturation =
      smoothPositive(x_solubility - xnacl(), _mass_fraction_smoothing_width) / x_solubility;
  const Real ddissolution_dsolid = _dissolution_rate_coefficient *
                                   dSmoothPositive(solidSalt(), _solid_salt_smoothing_width) *
                                   _saturation[_i][_liquid_phase] * smoothed_undersaturation;
  const Real dprecipitation_dsolid = _dcurrent_porosity_dsolid_salt *
                                     _saturation[_i][_liquid_phase] * _density[_i][_liquid_phase] *
                                     smoothPrecipitationRate();

  return -_source_sign * _test[_i][_qp] * (dprecipitation_dsolid - ddissolution_dsolid);
}
