//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, see LICENSE for details

#include "ImpresKinEquilibriumWaterEvaporation.h"
#include "ImpresKinBrineCO2.h"

registerMooseObject("ImpresKinApp", ImpresKinEquilibriumWaterEvaporation);

InputParameters
ImpresKinEquilibriumWaterEvaporation::validParams()
{
  InputParameters params = Kernel::validParams();
  params.addRequiredParam<UserObjectName>(
      "PorousFlowDictator", "The UserObject that holds the list of PorousFlow variable names.");
  params.addParam<Real>("gas_water_mass_fraction_limit",
                        0.0,
                        "Constant equilibrium H2O mass fraction in the gas phase");
  params.addParam<UserObjectName>(
      "fluid_state",
      "ImpresKinBrineCO2 UserObject used to compute the equilibrium gas-phase H2O mass fraction");
  params.addCoupledVar("xnacl", 0.0, "Aqueous NaCl mass fraction used by the BrineCO2 EOS");
  params.addParam<unsigned int>("gas_phase", 1, "Gas phase index");
  params.addParam<unsigned int>("water_component", 0, "H2O component index in the gas phase");
  params.addRangeCheckedParam<Real>(
      "minimum_gas_saturation",
      0.0,
      "minimum_gas_saturation >= 0 & minimum_gas_saturation < 1",
      "Gas saturation must be strictly greater than this value for equilibrium H2O to apply");
  MooseEnum unit_choice("Kelvin=0 Celsius=1", "Kelvin");
  params.addParam<MooseEnum>(
      "temperature_unit", unit_choice, "The unit of the temperature variable");
  params.addClassDescription(
      "Algebraically constrains gas-phase H2O to zero without gas and to its equilibrium mass "
      "fraction when gas saturation exceeds a strict threshold");
  return params;
}

ImpresKinEquilibriumWaterEvaporation::ImpresKinEquilibriumWaterEvaporation(
    const InputParameters & parameters)
  : Kernel(parameters),
    _dictator(getUserObject<PorousFlowDictator>("PorousFlowDictator")),
    _gas_phase(getParam<unsigned int>("gas_phase")),
    _water_component(getParam<unsigned int>("water_component")),
    _constant_gas_water_mass_fraction(getParam<Real>("gas_water_mass_fraction_limit")),
    _minimum_gas_saturation(getParam<Real>("minimum_gas_saturation")),
    _use_eos_limit(isParamValid("fluid_state")),
    _fluid_state(_use_eos_limit ? &getUserObject<ImpresKinBrineCO2>("fluid_state") : nullptr),
    _t_c2k(getParam<MooseEnum>("temperature_unit") == 0 ? 0.0 : 273.15),
    _saturation(getMaterialProperty<std::vector<Real>>("PorousFlow_saturation_nodal")),
    _porepressure(getMaterialProperty<std::vector<Real>>("PorousFlow_porepressure_nodal")),
    _dporepressure_dvar(
        getMaterialProperty<std::vector<std::vector<Real>>>("dPorousFlow_porepressure_nodal_dvar")),
    _temperature(getMaterialProperty<Real>("PorousFlow_temperature_nodal")),
    _dtemperature_dvar(
        getMaterialProperty<std::vector<Real>>("dPorousFlow_temperature_nodal_dvar")),
    _mass_frac(getMaterialProperty<std::vector<std::vector<Real>>>("PorousFlow_mass_frac_nodal")),
    _dmass_frac_dvar(getMaterialProperty<std::vector<std::vector<std::vector<Real>>>>(
        "dPorousFlow_mass_frac_nodal_dvar")),
    _is_xnacl_nodal(isCoupled("xnacl") ? getFieldVar("xnacl", 0)->isNodal() : false),
    _xnacl(_is_xnacl_nodal ? coupledDofValues("xnacl") : coupledValue("xnacl")),
    _xnacl_is_porflow_var(isCoupled("xnacl") && _dictator.isPorousFlowVariable(coupled("xnacl"))),
    _xvar(_xnacl_is_porflow_var ? _dictator.porousFlowVariableNum(coupled("xnacl")) : 0)
{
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
ImpresKinEquilibriumWaterEvaporation::computeQpResidual()
{
  const Real target = gasActive() ? equilibriumGasWaterMassFraction() : 0.0;
  return _test[_i][_qp] * (_mass_frac[_i][_gas_phase][_water_component] - target);
}

Real
ImpresKinEquilibriumWaterEvaporation::computeQpJacobian()
{
  if (_dictator.notPorousFlowVariable(_var.number()))
    return 0.0;

  return computeQpJac(_dictator.porousFlowVariableNum(_var.number()));
}

Real
ImpresKinEquilibriumWaterEvaporation::computeQpOffDiagJacobian(unsigned int jvar)
{
  if (_dictator.notPorousFlowVariable(jvar))
    return 0.0;

  return computeQpJac(_dictator.porousFlowVariableNum(jvar));
}

Real
ImpresKinEquilibriumWaterEvaporation::computeQpJac(unsigned int pvar) const
{
  if (_i != _j)
    return 0.0;

  Real equilibrium = 0.0;
  Real dequilibrium = 0.0;
  if (gasActive())
    equilibriumData(pvar, equilibrium, dequilibrium);

  return _test[_i][_qp] * (_dmass_frac_dvar[_i][_gas_phase][_water_component][pvar] - dequilibrium);
}

bool
ImpresKinEquilibriumWaterEvaporation::gasActive() const
{
  return _saturation[_i][_gas_phase] > _minimum_gas_saturation;
}

Real
ImpresKinEquilibriumWaterEvaporation::equilibriumGasWaterMassFraction() const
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

void
ImpresKinEquilibriumWaterEvaporation::equilibriumData(unsigned int pvar,
                                                      Real & value,
                                                      Real & derivative) const
{
  derivative = 0.0;
  if (!_use_eos_limit)
  {
    value = _constant_gas_water_mass_fraction;
    return;
  }

  const unsigned int pidx = _fluid_state->getPressureIndex();
  const unsigned int Tidx = _fluid_state->getTemperatureIndex();
  const unsigned int Xidx = _fluid_state->getXIndex();

  ADReal pressure = _porepressure[_i][_gas_phase];
  ADReal temperature = _temperature[_i] + _t_c2k;
  ADReal xnacl_ad = xnacl();
  Moose::derivInsert(pressure.derivatives(), pidx, 1.0);
  Moose::derivInsert(temperature.derivatives(), Tidx, 1.0);
  Moose::derivInsert(xnacl_ad.derivatives(), Xidx, 1.0);

  ADReal xco2 = 0.0;
  ADReal yh2o = 0.0;
  _fluid_state->equilibriumMassFractions(pressure, temperature, xnacl_ad, xco2, yh2o);

  value = yh2o.value();
  derivative = yh2o.derivatives()[pidx] * _dporepressure_dvar[_i][_gas_phase][pvar] +
               yh2o.derivatives()[Tidx] * _dtemperature_dvar[_i][pvar] +
               yh2o.derivatives()[Xidx] * (pvar == _xvar && _xnacl_is_porflow_var ? 1.0 : 0.0);
}

Real
ImpresKinEquilibriumWaterEvaporation::xnacl() const
{
  return _is_xnacl_nodal ? _xnacl[_i] : _xnacl[_qp];
}
