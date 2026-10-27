//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "FVImpresKinKineticSaltPrecipitation.h"
#include "BrineFluidProperties.h"

registerADMooseObject("ImpresKinApp", FVImpresKinKineticSaltPrecipitation);
registerADMooseObject("ImpresKinApp", FVImpresKinKineticSaltPrecipitationCurrentPorosity);
registerADMooseObject("ImpresKinApp", FVImpresKinKineticSaltPrecipitationSmoothCurrentPorosity);
registerADMooseObject("ImpresKinApp", FVImpresKinKineticSaltPrecipitationSmoothCoupledPorosity);

InputParameters
FVImpresKinKineticSaltPrecipitation::validParams()
{
  InputParameters params = FVElementalKernel::validParams();
  params.addRequiredParam<UserObjectName>(
      "PorousFlowDictator", "The UserObject that holds the list of PorousFlow variable names.");
  params.addRequiredParam<MooseFunctorName>("xnacl", "Aqueous NaCl mass fraction functor");
  params.addRequiredParam<MooseFunctorName>(
      "solid_salt", "Solid halite mass per unit bulk porous-medium volume functor");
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
  params.addParam<Real>("source_sign",
                        -1.0,
                        "Use -1 in the dissolved-salt equation and 1 in the solid-salt equation");
  MooseEnum unit_choice("Kelvin=0 Celsius=1", "Kelvin");
  params.addParam<MooseEnum>(
      "temperature_unit", unit_choice, "The unit of the PorousFlow temperature");
  params.addClassDescription(
      "FV/AD reversible kinetic halite precipitation and dissolution source or sink");
  return params;
}

FVImpresKinKineticSaltPrecipitation::FVImpresKinKineticSaltPrecipitation(
    const InputParameters & parameters)
  : FVElementalKernel(parameters),
    _dictator(getUserObject<PorousFlowDictator>("PorousFlowDictator")),
    _liquid_phase(getParam<unsigned int>("liquid_phase")),
    _rate_coefficient(getParam<Real>("rate_coefficient")),
    _dissolution_rate_coefficient(getParam<Real>("dissolution_rate_coefficient")),
    _constant_solubility(getParam<Real>("solubility")),
    _use_eos_solubility(isParamValid("brine_fp")),
    _brine_fp(_use_eos_solubility ? &getUserObject<BrineFluidProperties>("brine_fp") : nullptr),
    _source_sign(getParam<Real>("source_sign")),
    _t_c2k(getParam<MooseEnum>("temperature_unit") == 0 ? 0.0 : 273.15),
    _porosity_old(getMaterialPropertyOld<Real>("PorousFlow_porosity_qp")),
    _saturation(getADMaterialProperty<std::vector<Real>>("PorousFlow_saturation_qp")),
    _density(getADMaterialProperty<std::vector<Real>>("PorousFlow_fluid_phase_density_qp")),
    _temperature(getADMaterialProperty<Real>("PorousFlow_temperature_qp")),
    _xnacl(getFunctor<ADReal>("xnacl")),
    _solid_salt(getFunctor<ADReal>("solid_salt"))
{
  if (_liquid_phase >= _dictator.numPhases())
    paramError("liquid_phase", "The liquid phase index must be less than the number of phases");
  if (!_use_eos_solubility && _constant_solubility <= 0.0)
    paramError("solubility", "Provide either a positive constant solubility or brine_fp");
  if (_source_sign != -1.0 && _source_sign != 1.0)
    paramError("source_sign", "source_sign must be either -1 or 1");
}

ADReal
FVImpresKinKineticSaltPrecipitation::computeQpResidual()
{
  return -_source_sign * netTransfer();
}

ADReal
FVImpresKinKineticSaltPrecipitation::xnacl() const
{
  return _xnacl(makeElemArg(_current_elem), determineState());
}

ADReal
FVImpresKinKineticSaltPrecipitation::solidSalt() const
{
  return _solid_salt(makeElemArg(_current_elem), determineState());
}

ADReal
FVImpresKinKineticSaltPrecipitation::solubility() const
{
  return _use_eos_solubility ? _brine_fp->haliteSolubility(_temperature[_qp] + _t_c2k)
                             : ADReal(_constant_solubility);
}

ADReal
FVImpresKinKineticSaltPrecipitation::positivePart(const ADReal & value) const
{
  return MetaPhysicL::raw_value(value) > 0.0 ? value : ADReal(0.0);
}

ADReal
FVImpresKinKineticSaltPrecipitation::porosity() const
{
  return _porosity_old[_qp];
}

ADReal
FVImpresKinKineticSaltPrecipitation::precipitationRate() const
{
  return _rate_coefficient * positivePart(xnacl() - solubility());
}

ADReal
FVImpresKinKineticSaltPrecipitation::dissolutionRate() const
{
  const ADReal x_solubility = solubility();
  const ADReal solid = solidSalt();
  const ADReal available_solid = MetaPhysicL::raw_value(solid) >= 0.0 ? solid : ADReal(0.0);
  return _dissolution_rate_coefficient * available_solid * _saturation[_qp][_liquid_phase] *
         positivePart(1.0 - xnacl() / x_solubility);
}

ADReal
FVImpresKinKineticSaltPrecipitation::netTransfer() const
{
  const ADReal precipitation = porosity() * _saturation[_qp][_liquid_phase] *
                               _density[_qp][_liquid_phase] * precipitationRate();
  return precipitation - dissolutionRate();
}

InputParameters
FVImpresKinKineticSaltPrecipitationCurrentPorosity::validParams()
{
  InputParameters params = FVImpresKinKineticSaltPrecipitation::validParams();
  params.addClassDescription("FV/AD reversible kinetic halite transfer using current porosity");
  return params;
}

FVImpresKinKineticSaltPrecipitationCurrentPorosity::
    FVImpresKinKineticSaltPrecipitationCurrentPorosity(const InputParameters & parameters)
  : FVImpresKinKineticSaltPrecipitation(parameters),
    _current_porosity(getADMaterialProperty<Real>("PorousFlow_porosity_qp"))
{
}

ADReal
FVImpresKinKineticSaltPrecipitationCurrentPorosity::porosity() const
{
  return _current_porosity[_qp];
}

InputParameters
FVImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::validParams()
{
  InputParameters params = FVImpresKinKineticSaltPrecipitationCurrentPorosity::validParams();
  params.addRangeCheckedParam<Real>("mass_fraction_smoothing_width",
                                    1.0e-5,
                                    "mass_fraction_smoothing_width > 0",
                                    "Width of the C1 NaCl mass-fraction activation transition");
  params.addRangeCheckedParam<Real>("solid_salt_smoothing_width",
                                    1.0e-6,
                                    "solid_salt_smoothing_width > 0",
                                    "Width of the C1 solid-salt availability transition");
  params.addParam<Real>(
      "current_porosity_solid_salt_derivative",
      0.0,
      "Compatibility parameter from the non-AD kernel; ignored because FV AD obtains this "
      "derivative directly from the current-porosity material");
  params.addClassDescription(
      "FV/AD reversible kinetic halite transfer with C1 switches and current porosity");
  return params;
}

FVImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::
    FVImpresKinKineticSaltPrecipitationSmoothCurrentPorosity(const InputParameters & parameters)
  : FVImpresKinKineticSaltPrecipitationCurrentPorosity(parameters),
    _mass_fraction_smoothing_width(getParam<Real>("mass_fraction_smoothing_width")),
    _solid_salt_smoothing_width(getParam<Real>("solid_salt_smoothing_width"))
{
}

ADReal
FVImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::smoothPositive(const ADReal & value,
                                                                         Real width) const
{
  const Real raw = MetaPhysicL::raw_value(value);
  if (raw <= 0.0)
    return 0.0;
  if (raw >= width)
    return value;
  const ADReal scaled = value / width;
  return width * scaled * scaled * (2.0 - scaled);
}

ADReal
FVImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::precipitationRate() const
{
  return _rate_coefficient * smoothPositive(xnacl() - solubility(), _mass_fraction_smoothing_width);
}

ADReal
FVImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::dissolutionRate() const
{
  const ADReal x_solubility = solubility();
  const ADReal undersaturation =
      smoothPositive(x_solubility - xnacl(), _mass_fraction_smoothing_width) / x_solubility;
  return _dissolution_rate_coefficient * smoothPositive(solidSalt(), _solid_salt_smoothing_width) *
         _saturation[_qp][_liquid_phase] * undersaturation;
}

InputParameters
FVImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::validParams()
{
  InputParameters params = FVImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::validParams();
  params.addClassDescription(
      "FV/AD smooth kinetic salt transfer with fully coupled current porosity");
  return params;
}

FVImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::
    FVImpresKinKineticSaltPrecipitationSmoothCoupledPorosity(const InputParameters & parameters)
  : FVImpresKinKineticSaltPrecipitationSmoothCurrentPorosity(parameters)
{
}
