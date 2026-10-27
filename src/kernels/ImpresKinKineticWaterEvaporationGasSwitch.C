//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, see LICENSE for details

#include "ImpresKinKineticWaterEvaporationGasSwitch.h"
#include "ImpresKinBrineCO2.h"

#include <algorithm>

registerMooseObject("ImpresKinApp", ImpresKinKineticWaterEvaporationGasSwitch);

InputParameters
ImpresKinKineticWaterEvaporationGasSwitch::validParams()
{
  InputParameters params = TimeKernel::validParams();
  params.addRequiredParam<UserObjectName>(
      "PorousFlowDictator", "The UserObject that holds the list of PorousFlow variable names.");
  params.addRequiredParam<Real>("rate_coefficient", "Evaporation rate coefficient, in 1/time");
  params.addParam<Real>(
      "gas_water_mass_fraction_limit", 0.0, "Constant maximum H2O mass fraction in the gas phase");
  params.addParam<UserObjectName>(
      "fluid_state",
      "ImpresKinBrineCO2 UserObject used to compute the gas-phase H2O solubility limit");
  params.addCoupledVar("xnacl", 0.0, "Aqueous NaCl mass fraction used by the BrineCO2 EOS");
  params.addParam<unsigned int>("liquid_phase", 0, "Aqueous phase index");
  params.addParam<unsigned int>("gas_phase", 1, "Gas phase index");
  params.addParam<unsigned int>("water_component", 0, "H2O component index");
  params.addRangeCheckedParam<Real>(
      "minimum_gas_saturation",
      0.0,
      "minimum_gas_saturation >= 0 & minimum_gas_saturation < 1",
      "Gas saturation must be strictly greater than this value for evaporation to be active");
  params.addParam<Real>(
      "source_sign",
      1.0,
      "Use 1 for a RHS source term and -1 for a RHS sink term in the variable equation");
  MooseEnum unit_choice("Kelvin=0 Celsius=1", "Kelvin");
  params.addParam<MooseEnum>(
      "temperature_unit", unit_choice, "The unit of the temperature variable");
  params.addClassDescription("Kinetic water evaporation using current porosity and a strict "
                             "gas-saturation on/off switch, with no CO2 activation factor");
  return params;
}

ImpresKinKineticWaterEvaporationGasSwitch::ImpresKinKineticWaterEvaporationGasSwitch(
    const InputParameters & parameters)
  : TimeKernel(parameters),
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
    _porosity(getMaterialProperty<Real>("PorousFlow_porosity_nodal")),
    _dporosity_dvar(getMaterialProperty<std::vector<Real>>("dPorousFlow_porosity_nodal_dvar")),
    _saturation(getMaterialProperty<std::vector<Real>>("PorousFlow_saturation_nodal")),
    _dsaturation_dvar(
        getMaterialProperty<std::vector<std::vector<Real>>>("dPorousFlow_saturation_nodal_dvar")),
    _density(getMaterialProperty<std::vector<Real>>("PorousFlow_fluid_phase_density_nodal")),
    _ddensity_dvar(getMaterialProperty<std::vector<std::vector<Real>>>(
        "dPorousFlow_fluid_phase_density_nodal_dvar")),
    _porepressure(getMaterialProperty<std::vector<Real>>("PorousFlow_porepressure_nodal")),
    _temperature(getMaterialProperty<Real>("PorousFlow_temperature_nodal")),
    _mass_frac(getMaterialProperty<std::vector<std::vector<Real>>>("PorousFlow_mass_frac_nodal")),
    _dmass_frac_dvar(getMaterialProperty<std::vector<std::vector<std::vector<Real>>>>(
        "dPorousFlow_mass_frac_nodal_dvar")),
    _is_xnacl_nodal(isCoupled("xnacl") ? getFieldVar("xnacl", 0)->isNodal() : false),
    _xnacl(_is_xnacl_nodal ? coupledDofValues("xnacl") : coupledValue("xnacl"))
{
  if (_liquid_phase >= _dictator.numPhases())
    paramError("liquid_phase", "The liquid phase index must be less than the number of phases");

  if (_gas_phase >= _dictator.numPhases())
    paramError("gas_phase", "The gas phase index must be less than the number of phases");

  if (_water_component >= _dictator.numComponents())
    paramError("water_component",
               "The water component index must be less than the number of components");

  if (!_use_eos_limit && _constant_gas_water_mass_fraction <= 0.0)
    paramError("gas_water_mass_fraction_limit",
               "Provide either a positive constant gas_water_mass_fraction_limit or fluid_state");
}

Real
ImpresKinKineticWaterEvaporationGasSwitch::computeQpResidual()
{
  const Real source =
      _porosity[_i] * _saturation[_i][_liquid_phase] * _density[_i][_liquid_phase] * rate();

  return -_source_sign * _test[_i][_qp] * source;
}

Real
ImpresKinKineticWaterEvaporationGasSwitch::computeQpJacobian()
{
  if (_dictator.notPorousFlowVariable(_var.number()))
    return 0.0;

  return computeQpJac(_dictator.porousFlowVariableNum(_var.number()));
}

Real
ImpresKinKineticWaterEvaporationGasSwitch::computeQpOffDiagJacobian(unsigned int jvar)
{
  if (_dictator.notPorousFlowVariable(jvar))
    return 0.0;

  return computeQpJac(_dictator.porousFlowVariableNum(jvar));
}

Real
ImpresKinKineticWaterEvaporationGasSwitch::computeQpJac(unsigned int pvar)
{
  if (_i != _j)
    return 0.0;

  const Real q = rate();
  const Real undersaturation =
      equilibriumGasWaterMassFraction() - _mass_frac[_i][_gas_phase][_water_component];
  Real dq = 0.0;

  // The hard gas-presence switch has no derivative away from its discontinuity.
  if (gasActive() && undersaturation > 0.0)
    dq = -_rate_coefficient * _dmass_frac_dvar[_i][_gas_phase][_water_component][pvar];

  const Real storage = _saturation[_i][_liquid_phase] * _density[_i][_liquid_phase];
  const Real dstorage = _dsaturation_dvar[_i][_liquid_phase][pvar] * _density[_i][_liquid_phase] +
                        _saturation[_i][_liquid_phase] * _ddensity_dvar[_i][_liquid_phase][pvar];

  const Real dsource =
      _dporosity_dvar[_i][pvar] * storage * q + _porosity[_i] * (dstorage * q + storage * dq);

  return -_source_sign * _test[_i][_qp] * dsource;
}

bool
ImpresKinKineticWaterEvaporationGasSwitch::gasActive() const
{
  return _saturation[_i][_gas_phase] > _minimum_gas_saturation;
}

Real
ImpresKinKineticWaterEvaporationGasSwitch::rate() const
{
  if (!gasActive())
    return 0.0;

  return _rate_coefficient *
         std::max(equilibriumGasWaterMassFraction() - _mass_frac[_i][_gas_phase][_water_component],
                  0.0);
}

Real
ImpresKinKineticWaterEvaporationGasSwitch::equilibriumGasWaterMassFraction() const
{
  if (!_use_eos_limit)
    return _constant_gas_water_mass_fraction;

  ADReal xco2 = 0.0;
  ADReal yh2o = 0.0;
  _fluid_state->equilibriumMassFractions(ADReal(_porepressure[_i][_gas_phase]),
                                         ADReal(_temperature[_i] + _t_c2k),
                                         ADReal(xnacl()),
                                         xco2,
                                         yh2o);
  return yh2o.value();
}

Real
ImpresKinKineticWaterEvaporationGasSwitch::xnacl() const
{
  return _is_xnacl_nodal ? _xnacl[_i] : _xnacl[_qp];
}
