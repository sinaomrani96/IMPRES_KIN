//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ADImpresKinKineticSaltPrecipitation.h"
#include "BrineFluidProperties.h"

registerADMooseObject("ImpresKinApp", ADImpresKinKineticSaltPrecipitation);
registerADMooseObject("ImpresKinApp", ADImpresKinKineticSaltPrecipitationCurrentPorosity);
registerADMooseObject("ImpresKinApp", ADImpresKinKineticSaltPrecipitationSmoothCurrentPorosity);
registerADMooseObject("ImpresKinApp", ADImpresKinKineticSaltPrecipitationSmoothCoupledPorosity);

InputParameters
ADImpresKinKineticSaltPrecipitation::validParams()
{
  InputParameters params = ADTimeKernel::validParams();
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
  params.addPrivateParam<bool>("solid_salt_is_porous_flow_variable", false);
  params.addClassDescription(
      "AD reversible kinetic halite precipitation and dissolution source or sink");
  return params;
}

ADImpresKinKineticSaltPrecipitation::ADImpresKinKineticSaltPrecipitation(
    const InputParameters & parameters)
  : ADTimeKernel(parameters),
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
    _saturation(getADMaterialProperty<std::vector<Real>>("PorousFlow_saturation_nodal")),
    _density(getADMaterialProperty<std::vector<Real>>("PorousFlow_fluid_phase_density_nodal")),
    _temperature(getADMaterialProperty<Real>("PorousFlow_temperature_nodal")),
    _is_xnacl_nodal(getFieldVar("xnacl", 0)->isNodal()),
    _xnacl(_is_xnacl_nodal ? adCoupledDofValues("xnacl") : adCoupledValue("xnacl")),
    _xnacl_varnum(coupled("xnacl")),
    _is_solid_salt_nodal(getFieldVar("solid_salt", 0)->isNodal()),
    _solid_salt(_is_solid_salt_nodal ? adCoupledDofValues("solid_salt")
                                     : adCoupledValue("solid_salt")),
    _solid_salt_varnum(coupled("solid_salt"))
{
  if (_liquid_phase >= _dictator.numPhases())
    paramError("liquid_phase", "The liquid phase index must be less than the number of phases");
  if (!_dictator.isPorousFlowVariable(_xnacl_varnum))
    paramError("xnacl", "xnacl must be listed as a PorousFlow variable in PorousFlowDictator");
  if (!getParam<bool>("solid_salt_is_porous_flow_variable") &&
      _dictator.isPorousFlowVariable(_solid_salt_varnum))
    paramError("solid_salt", "solid_salt must not be listed as a PorousFlow variable");
  if (getParam<bool>("solid_salt_is_porous_flow_variable") &&
      !_dictator.isPorousFlowVariable(_solid_salt_varnum))
    paramError("solid_salt", "solid_salt must be listed as a PorousFlow variable");
  if (!_use_eos_solubility && _constant_solubility <= 0.0)
    paramError("solubility", "Provide either a positive constant solubility or brine_fp");
  if (_source_sign != -1.0 && _source_sign != 1.0)
    paramError("source_sign", "source_sign must be either -1 or 1");
}

ADReal
ADImpresKinKineticSaltPrecipitation::computeQpResidual()
{
  return -_source_sign * _test[_i][_qp] * netTransfer();
}

ADReal
ADImpresKinKineticSaltPrecipitation::xnacl() const
{
  return _is_xnacl_nodal ? _xnacl[_i] : _xnacl[_qp];
}

ADReal
ADImpresKinKineticSaltPrecipitation::solidSalt() const
{
  return _is_solid_salt_nodal ? _solid_salt[_i] : _solid_salt[_qp];
}

ADReal
ADImpresKinKineticSaltPrecipitation::solubility() const
{
  return _use_eos_solubility ? _brine_fp->haliteSolubility(_temperature[_i] + _t_c2k)
                             : ADReal(_constant_solubility);
}

ADReal
ADImpresKinKineticSaltPrecipitation::positivePart(const ADReal & value) const
{
  return MetaPhysicL::raw_value(value) > 0.0 ? value : ADReal(0.0);
}

ADReal
ADImpresKinKineticSaltPrecipitation::porosity() const
{
  return _porosity_old[_i];
}

ADReal
ADImpresKinKineticSaltPrecipitation::precipitationRate() const
{
  return _rate_coefficient * positivePart(xnacl() - solubility());
}

ADReal
ADImpresKinKineticSaltPrecipitation::dissolutionRate() const
{
  const ADReal x_solubility = solubility();
  const ADReal solid = solidSalt();
  // Match the original kernel's admissible right derivative at the nonnegative solid bound.
  const ADReal available_solid = MetaPhysicL::raw_value(solid) >= 0.0 ? solid : ADReal(0.0);
  return _dissolution_rate_coefficient * available_solid * _saturation[_i][_liquid_phase] *
         positivePart(1.0 - xnacl() / x_solubility);
}

ADReal
ADImpresKinKineticSaltPrecipitation::netTransfer() const
{
  const ADReal precipitation = porosity() * _saturation[_i][_liquid_phase] *
                               _density[_i][_liquid_phase] * precipitationRate();
  return precipitation - dissolutionRate();
}

InputParameters
ADImpresKinKineticSaltPrecipitationCurrentPorosity::validParams()
{
  InputParameters params = ADImpresKinKineticSaltPrecipitation::validParams();
  params.addClassDescription(
      "AD reversible kinetic halite precipitation and dissolution using current porosity");
  return params;
}

ADImpresKinKineticSaltPrecipitationCurrentPorosity::
    ADImpresKinKineticSaltPrecipitationCurrentPorosity(const InputParameters & parameters)
  : ADImpresKinKineticSaltPrecipitation(parameters),
    _current_porosity(getADMaterialProperty<Real>("PorousFlow_porosity_nodal"))
{
}

ADReal
ADImpresKinKineticSaltPrecipitationCurrentPorosity::porosity() const
{
  return _current_porosity[_i];
}

InputParameters
ADImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::validParams()
{
  InputParameters params = ADImpresKinKineticSaltPrecipitationCurrentPorosity::validParams();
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
      "Compatibility parameter from the non-AD kernel; ignored because AD obtains this "
      "derivative directly from the current-porosity material");
  params.addClassDescription(
      "AD reversible kinetic halite transfer with C1 switches and current porosity");
  return params;
}

ADImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::
    ADImpresKinKineticSaltPrecipitationSmoothCurrentPorosity(const InputParameters & parameters)
  : ADImpresKinKineticSaltPrecipitationCurrentPorosity(parameters),
    _mass_fraction_smoothing_width(getParam<Real>("mass_fraction_smoothing_width")),
    _solid_salt_smoothing_width(getParam<Real>("solid_salt_smoothing_width"))
{
}

ADReal
ADImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::smoothPositive(const ADReal & value,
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
ADImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::precipitationRate() const
{
  return _rate_coefficient * smoothPositive(xnacl() - solubility(), _mass_fraction_smoothing_width);
}

ADReal
ADImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::dissolutionRate() const
{
  const ADReal x_solubility = solubility();
  const ADReal undersaturation =
      smoothPositive(x_solubility - xnacl(), _mass_fraction_smoothing_width) / x_solubility;
  return _dissolution_rate_coefficient * smoothPositive(solidSalt(), _solid_salt_smoothing_width) *
         _saturation[_i][_liquid_phase] * undersaturation;
}

InputParameters
ADImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::validParams()
{
  InputParameters params = ADImpresKinKineticSaltPrecipitationSmoothCurrentPorosity::validParams();
  params.set<bool>("solid_salt_is_porous_flow_variable") = true;
  params.addClassDescription(
      "AD smooth kinetic salt transfer with current porosity and fully coupled solid salt");
  return params;
}

ADImpresKinKineticSaltPrecipitationSmoothCoupledPorosity::
    ADImpresKinKineticSaltPrecipitationSmoothCoupledPorosity(const InputParameters & parameters)
  : ADImpresKinKineticSaltPrecipitationSmoothCurrentPorosity(parameters)
{
}
