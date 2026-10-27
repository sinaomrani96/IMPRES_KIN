#include "ImpresKinKineticWaterEvaporationLiquidCapacity.h"
#include "ImpresKinBrineCO2.h"

#include <algorithm>

registerMooseObject("ImpresKinApp", ImpresKinKineticWaterEvaporationLiquidCapacity);

InputParameters
ImpresKinKineticWaterEvaporationLiquidCapacity::validParams()
{
  InputParameters params = ImpresKinKineticWaterEvaporationCurrentPorosity::validParams();
  params.addRangeCheckedParam<Real>("gas_saturation_transition_width",
                                    1.0e-6,
                                    "gas_saturation_transition_width > 0",
                                    "Width of the smooth gas-availability transition");
  params.addRangeCheckedParam<Real>("minimum_liquid_saturation",
                                    0.0,
                                    "minimum_liquid_saturation >= 0 & "
                                    "minimum_liquid_saturation < 1",
                                    "Liquid saturation below which transfer is inactive");
  params.addRangeCheckedParam<Real>("liquid_saturation_transition_width",
                                    1.0e-6,
                                    "liquid_saturation_transition_width > 0",
                                    "Width of the smooth liquid-availability transition");
  params.addParam<bool>(
      "regularize_inactive_gas",
      false,
      "Deprecated compatibility parameter; ignored because this object only models evaporation");
  params.addClassDescription(
      "One-way kinetic water evaporation scaled by liquid-phase storage capacity, using current "
      "porosity and smooth phase-availability transitions");
  return params;
}

ImpresKinKineticWaterEvaporationLiquidCapacity::ImpresKinKineticWaterEvaporationLiquidCapacity(
    const InputParameters & parameters)
  : ImpresKinKineticWaterEvaporationCurrentPorosity(parameters),
    _gas_saturation_transition_width(getParam<Real>("gas_saturation_transition_width")),
    _minimum_liquid_saturation(getParam<Real>("minimum_liquid_saturation")),
    _liquid_saturation_transition_width(getParam<Real>("liquid_saturation_transition_width")),
    _dporepressure_dvar(
        getMaterialProperty<std::vector<std::vector<Real>>>("dPorousFlow_porepressure_nodal_dvar")),
    _dtemperature_dvar(
        getMaterialProperty<std::vector<Real>>("dPorousFlow_temperature_nodal_dvar")),
    _xnacl_is_porflow_var(isCoupled("xnacl") && _dictator.isPorousFlowVariable(coupled("xnacl"))),
    _xvar(_xnacl_is_porflow_var ? _dictator.porousFlowVariableNum(coupled("xnacl")) : 0)
{
  if (_rate_coefficient <= 0.0)
    paramError("rate_coefficient", "rate_coefficient must be positive");

  if (_minimum_gas_saturation + _gas_saturation_transition_width > 1.0)
    paramError("gas_saturation_transition_width",
               "minimum_gas_saturation + gas_saturation_transition_width must not exceed 1");

  if (_minimum_liquid_saturation + _liquid_saturation_transition_width > 1.0)
    paramError("liquid_saturation_transition_width",
               "minimum_liquid_saturation + liquid_saturation_transition_width must not exceed "
               "1");
}

ImpresKinKineticWaterEvaporationLiquidCapacity::SmoothStep
ImpresKinKineticWaterEvaporationLiquidCapacity::phaseAvailability(Real saturation,
                                                                  Real minimum,
                                                                  Real width) const
{
  const Real scaled = (saturation - minimum) / width;
  if (scaled <= 0.0)
    return {0.0, 0.0};
  if (scaled >= 1.0)
    return {1.0, 0.0};

  return {scaled * scaled * (3.0 - 2.0 * scaled), 6.0 * scaled * (1.0 - scaled) / width};
}

void
ImpresKinKineticWaterEvaporationLiquidCapacity::equilibriumData(unsigned int pvar,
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

  ADReal xco2;
  ADReal yh2o;
  _fluid_state->equilibriumMassFractions(pressure, temperature, xnacl_ad, xco2, yh2o);

  value = yh2o.value();
  derivative = yh2o.derivatives()[pidx] * _dporepressure_dvar[_i][_gas_phase][pvar] +
               yh2o.derivatives()[Tidx] * _dtemperature_dvar[_i][pvar] +
               yh2o.derivatives()[Xidx] * (pvar == _xvar && _xnacl_is_porflow_var ? 1.0 : 0.0);
}

Real
ImpresKinKineticWaterEvaporationLiquidCapacity::transfer() const
{
  const Real gas_saturation = _saturation[_i][_gas_phase];
  const Real liquid_saturation = _saturation[_i][_liquid_phase];
  const auto gas_available =
      phaseAvailability(gas_saturation, _minimum_gas_saturation, _gas_saturation_transition_width);
  const auto liquid_available = phaseAvailability(
      liquid_saturation, _minimum_liquid_saturation, _liquid_saturation_transition_width);
  const Real deficit = std::max(
      equilibriumGasWaterMassFraction() - _mass_frac[_i][_gas_phase][_water_component], 0.0);

  return _current_porosity[_i] * liquid_saturation * _density[_i][_liquid_phase] *
         _rate_coefficient * gas_available.value * liquid_available.value * deficit;
}

Real
ImpresKinKineticWaterEvaporationLiquidCapacity::dTransfer(unsigned int pvar) const
{
  const Real gas_saturation = _saturation[_i][_gas_phase];
  const Real liquid_saturation = _saturation[_i][_liquid_phase];
  const Real liquid_density = _density[_i][_liquid_phase];
  const auto gas_available =
      phaseAvailability(gas_saturation, _minimum_gas_saturation, _gas_saturation_transition_width);
  const auto liquid_available = phaseAvailability(
      liquid_saturation, _minimum_liquid_saturation, _liquid_saturation_transition_width);

  Real equilibrium;
  Real dequilibrium;
  equilibriumData(pvar, equilibrium, dequilibrium);
  const Real deficit = equilibrium - _mass_frac[_i][_gas_phase][_water_component];
  if (deficit <= 0.0)
    return 0.0;

  const Real ddeficit = dequilibrium - _dmass_frac_dvar[_i][_gas_phase][_water_component][pvar];

  const Real dgas_saturation = _dsaturation_dvar[_i][_gas_phase][pvar];
  const Real dliquid_saturation = _dsaturation_dvar[_i][_liquid_phase][pvar];
  const Real dgas_available = gas_available.derivative * dgas_saturation;
  const Real dliquid_available = liquid_available.derivative * dliquid_saturation;

  const Real capacity = _current_porosity[_i] * liquid_saturation * liquid_density *
                        gas_available.value * liquid_available.value;
  const Real dcapacity =
      _dcurrent_porosity_dvar[_i][pvar] * liquid_saturation * liquid_density * gas_available.value *
          liquid_available.value +
      _current_porosity[_i] *
          (dliquid_saturation * liquid_density * gas_available.value * liquid_available.value +
           liquid_saturation * _ddensity_dvar[_i][_liquid_phase][pvar] * gas_available.value *
               liquid_available.value +
           liquid_saturation * liquid_density * dgas_available * liquid_available.value +
           liquid_saturation * liquid_density * gas_available.value * dliquid_available);

  return _rate_coefficient * (dcapacity * deficit + capacity * ddeficit);
}

Real
ImpresKinKineticWaterEvaporationLiquidCapacity::computeQpResidual()
{
  return -_source_sign * _test[_i][_qp] * transfer();
}

Real
ImpresKinKineticWaterEvaporationLiquidCapacity::computeQpJacobian()
{
  if (_dictator.notPorousFlowVariable(_var.number()))
    return 0.0;

  return computeQpLiquidCapacityJac(_dictator.porousFlowVariableNum(_var.number()));
}

Real
ImpresKinKineticWaterEvaporationLiquidCapacity::computeQpOffDiagJacobian(unsigned int jvar)
{
  if (_dictator.notPorousFlowVariable(jvar))
    return 0.0;

  return computeQpLiquidCapacityJac(_dictator.porousFlowVariableNum(jvar));
}

Real
ImpresKinKineticWaterEvaporationLiquidCapacity::computeQpLiquidCapacityJac(unsigned int pvar) const
{
  if (_i != _j)
    return 0.0;

  return -_source_sign * _test[_i][_qp] * dTransfer(pvar);
}
