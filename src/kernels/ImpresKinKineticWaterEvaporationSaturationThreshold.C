#include "ImpresKinKineticWaterEvaporationSaturationThreshold.h"

#include <algorithm>

registerMooseObject("ImpresKinApp", ImpresKinKineticWaterEvaporationSaturationThreshold);

InputParameters
ImpresKinKineticWaterEvaporationSaturationThreshold::validParams()
{
  InputParameters params = ImpresKinKineticWaterEvaporation::validParams();
  params.addRangeCheckedParam<Real>("gas_saturation_transition_width",
                                    1.0e-6,
                                    "gas_saturation_transition_width > 0",
                                    "Width over which evaporation smoothly becomes fully active");
  params.addClassDescription(
      "One-way kinetic water evaporation that is fully active above a gas-saturation threshold");
  return params;
}

ImpresKinKineticWaterEvaporationSaturationThreshold::
    ImpresKinKineticWaterEvaporationSaturationThreshold(const InputParameters & parameters)
  : ImpresKinKineticWaterEvaporation(parameters),
    _gas_saturation_transition_width(getParam<Real>("gas_saturation_transition_width"))
{
  if (_rate_coefficient <= 0.0)
    paramError("rate_coefficient", "rate_coefficient must be positive");

  if (_minimum_gas_saturation + _gas_saturation_transition_width > 1.0)
    paramError("gas_saturation_transition_width",
               "minimum_gas_saturation + gas_saturation_transition_width must not exceed 1");
}

ImpresKinKineticWaterEvaporationSaturationThreshold::SmoothStep
ImpresKinKineticWaterEvaporationSaturationThreshold::thresholdActivity() const
{
  const Real scaled =
      (_saturation[_i][_gas_phase] - _minimum_gas_saturation) / _gas_saturation_transition_width;
  if (scaled <= 0.0)
    return {0.0, 0.0};
  if (scaled >= 1.0)
    return {1.0, 0.0};

  return {scaled * scaled * (3.0 - 2.0 * scaled),
          6.0 * scaled * (1.0 - scaled) / _gas_saturation_transition_width};
}

Real
ImpresKinKineticWaterEvaporationSaturationThreshold::thresholdRate() const
{
  const Real deficit = std::max(
      equilibriumGasWaterMassFraction() - _mass_frac[_i][_gas_phase][_water_component], 0.0);
  return _rate_coefficient * thresholdActivity().value * deficit;
}

Real
ImpresKinKineticWaterEvaporationSaturationThreshold::computeQpResidual()
{
  const Real source = _porosity_old[_i] * _saturation[_i][_liquid_phase] *
                      _density[_i][_liquid_phase] * thresholdRate();

  return -_source_sign * _test[_i][_qp] * source;
}

Real
ImpresKinKineticWaterEvaporationSaturationThreshold::computeQpJacobian()
{
  if (_dictator.notPorousFlowVariable(_var.number()))
    return 0.0;

  return computeQpThresholdJac(_dictator.porousFlowVariableNum(_var.number()));
}

Real
ImpresKinKineticWaterEvaporationSaturationThreshold::computeQpOffDiagJacobian(unsigned int jvar)
{
  if (_dictator.notPorousFlowVariable(jvar))
    return 0.0;

  return computeQpThresholdJac(_dictator.porousFlowVariableNum(jvar));
}

Real
ImpresKinKineticWaterEvaporationSaturationThreshold::computeQpThresholdJac(unsigned int pvar) const
{
  if (_i != _j)
    return 0.0;

  const auto activity = thresholdActivity();
  const Real deficit =
      equilibriumGasWaterMassFraction() - _mass_frac[_i][_gas_phase][_water_component];
  const Real q = thresholdRate();
  Real dq = 0.0;

  if (deficit > 0.0)
    dq = _rate_coefficient *
         (activity.derivative * _dsaturation_dvar[_i][_gas_phase][pvar] * deficit -
          activity.value * _dmass_frac_dvar[_i][_gas_phase][_water_component][pvar]);

  const Real storage = _saturation[_i][_liquid_phase] * _density[_i][_liquid_phase];
  const Real dstorage = _dsaturation_dvar[_i][_liquid_phase][pvar] * _density[_i][_liquid_phase] +
                        _saturation[_i][_liquid_phase] * _ddensity_dvar[_i][_liquid_phase][pvar];

  return -_source_sign * _test[_i][_qp] * _porosity_old[_i] * (dstorage * q + storage * dq);
}
