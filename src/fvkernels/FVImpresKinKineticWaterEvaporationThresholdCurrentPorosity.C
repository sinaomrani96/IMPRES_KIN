//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "FVImpresKinKineticWaterEvaporationThresholdCurrentPorosity.h"
#include "ImpresKinBrineCO2.h"

registerADMooseObject("ImpresKinApp", FVImpresKinKineticWaterEvaporationThresholdCurrentPorosity);

InputParameters
FVImpresKinKineticWaterEvaporationThresholdCurrentPorosity::validParams()
{
  InputParameters params = FVElementalKernel::validParams();
  params.addRequiredParam<UserObjectName>("PorousFlowDictator",
                                          "The UserObject holding the PorousFlow variable names");
  params.addRequiredParam<Real>("rate_coefficient", "Evaporation rate coefficient, in 1/time");
  params.addParam<Real>(
      "gas_water_mass_fraction_limit", 0.0, "Constant maximum H2O mass fraction in gas");
  params.addParam<UserObjectName>(
      "fluid_state", "ImpresKinBrineCO2 object used to compute the gas H2O equilibrium limit");
  params.addParam<MooseFunctorName>("xnacl", 0.0, "Aqueous NaCl mass fraction functor");
  params.addParam<unsigned int>("liquid_phase", 0, "Aqueous phase index");
  params.addParam<unsigned int>("gas_phase", 1, "Gas phase index");
  params.addParam<unsigned int>("water_component", 0, "Gas H2O component index");
  params.addRangeCheckedParam<Real>("minimum_gas_saturation",
                                    0.0,
                                    "minimum_gas_saturation >= 0 & minimum_gas_saturation < 1",
                                    "Gas saturation below which evaporation is inactive");
  params.addParam<Real>(
      "source_sign", 1.0, "Use 1 in the gas-water equation and -1 in the liquid-water equation");
  MooseEnum unit_choice("Kelvin=0 Celsius=1", "Kelvin");
  params.addParam<MooseEnum>(
      "temperature_unit", unit_choice, "The unit of the PorousFlow temperature");
  params.addClassDescription(
      "FV/AD kinetic water evaporation with hard gas-saturation activation and current porosity");
  return params;
}

FVImpresKinKineticWaterEvaporationThresholdCurrentPorosity::
    FVImpresKinKineticWaterEvaporationThresholdCurrentPorosity(const InputParameters & parameters)
  : FVElementalKernel(parameters),
    _dictator(getUserObject<PorousFlowDictator>("PorousFlowDictator")),
    _liquid_phase(getParam<unsigned int>("liquid_phase")),
    _gas_phase(getParam<unsigned int>("gas_phase")),
    _water_component(getParam<unsigned int>("water_component")),
    _rate_coefficient(getParam<Real>("rate_coefficient")),
    _constant_gas_water_mass_fraction(getParam<Real>("gas_water_mass_fraction_limit")),
    _minimum_gas_saturation(getParam<Real>("minimum_gas_saturation")),
    _use_eos_limit(isParamValid("fluid_state")),
    _fluid_state(_use_eos_limit ? &getUserObject<ImpresKinBrineCO2>("fluid_state") : nullptr),
    _source_sign(getParam<Real>("source_sign")),
    _t_c2k(getParam<MooseEnum>("temperature_unit") == 0 ? 0.0 : 273.15),
    _porosity(getADMaterialProperty<Real>("PorousFlow_porosity_qp")),
    _saturation(getADMaterialProperty<std::vector<Real>>("PorousFlow_saturation_qp")),
    _density(getADMaterialProperty<std::vector<Real>>("PorousFlow_fluid_phase_density_qp")),
    _porepressure(getADMaterialProperty<std::vector<Real>>("PorousFlow_porepressure_qp")),
    _temperature(getADMaterialProperty<Real>("PorousFlow_temperature_qp")),
    _mass_frac(getADMaterialProperty<std::vector<std::vector<Real>>>("PorousFlow_mass_frac_qp")),
    _xnacl(getFunctor<ADReal>("xnacl"))
{
  if (_liquid_phase >= _dictator.numPhases())
    paramError("liquid_phase", "The liquid phase index must be less than the number of phases");
  if (_gas_phase >= _dictator.numPhases())
    paramError("gas_phase", "The gas phase index must be less than the number of phases");
  if (_water_component >= _dictator.numComponents())
    paramError("water_component",
               "The water component index must be less than the component count");
  if (!_use_eos_limit && _constant_gas_water_mass_fraction <= 0.0)
    paramError("gas_water_mass_fraction_limit",
               "Provide either a positive gas_water_mass_fraction_limit or fluid_state");
  if (_source_sign != -1.0 && _source_sign != 1.0)
    paramError("source_sign", "source_sign must be either -1 or 1");
}

ADReal
FVImpresKinKineticWaterEvaporationThresholdCurrentPorosity::positivePart(const ADReal & value) const
{
  return MetaPhysicL::raw_value(value) > 0.0 ? value : ADReal(0.0);
}

ADReal
FVImpresKinKineticWaterEvaporationThresholdCurrentPorosity::equilibriumGasWaterMassFraction() const
{
  if (!_use_eos_limit)
    return _constant_gas_water_mass_fraction;

  ADReal xco2 = 0.0;
  ADReal yh2o = 0.0;
  _fluid_state->equilibriumMassFractions(_porepressure[_qp][_gas_phase],
                                         _temperature[_qp] + _t_c2k,
                                         _xnacl(makeElemArg(_current_elem), determineState()),
                                         xco2,
                                         yh2o);
  return yh2o;
}

ADReal
FVImpresKinKineticWaterEvaporationThresholdCurrentPorosity::computeQpResidual()
{
  if (MetaPhysicL::raw_value(_saturation[_qp][_gas_phase]) <= _minimum_gas_saturation)
    return 0.0;

  const ADReal rate =
      _rate_coefficient * positivePart(equilibriumGasWaterMassFraction() -
                                       _mass_frac[_qp][_gas_phase][_water_component]);
  const ADReal source =
      _porosity[_qp] * _saturation[_qp][_liquid_phase] * _density[_qp][_liquid_phase] * rate;
  return -_source_sign * source;
}
