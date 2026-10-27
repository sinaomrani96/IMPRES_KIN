#include "ImpresKinKineticWaterEvaporation.h"
#include "ImpresKinBrineCO2.h"

#include <algorithm>

registerMooseObject("ImpresKinApp", ImpresKinKineticWaterEvaporation);

InputParameters
ImpresKinKineticWaterEvaporation::validParams()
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
  params.addParam<unsigned int>("co2_component", 2, "CO2 component index");
  params.addRangeCheckedParam<Real>("minimum_gas_saturation",
                                    0.0,
                                    "minimum_gas_saturation >= 0 & minimum_gas_saturation < 1",
                                    "Gas saturation below which evaporation is inactive");
  params.addRangeCheckedParam<Real>(
      "minimum_gas_co2_mass_fraction",
      0.0,
      "minimum_gas_co2_mass_fraction >= 0 & minimum_gas_co2_mass_fraction < 1",
      "Gas-phase CO2 mass fraction below which evaporation is inactive");
  params.addParam<Real>(
      "source_sign",
      1.0,
      "Use 1 for a RHS source term and -1 for a RHS sink term in the variable equation");
  MooseEnum unit_choice("Kelvin=0 Celsius=1", "Kelvin");
  params.addParam<MooseEnum>(
      "temperature_unit", unit_choice, "The unit of the temperature variable");
  params.addClassDescription("Kinetic water evaporation term driven by undersaturation of H2O in "
                             "the gas phase");
  return params;
}

ImpresKinKineticWaterEvaporation::ImpresKinKineticWaterEvaporation(
    const InputParameters & parameters)
  : TimeKernel(parameters),
    _dictator(getUserObject<PorousFlowDictator>("PorousFlowDictator")),
    _liquid_phase(getParam<unsigned int>("liquid_phase")),
    _gas_phase(getParam<unsigned int>("gas_phase")),
    _water_component(getParam<unsigned int>("water_component")),
    _co2_component(getParam<unsigned int>("co2_component")),
    _rate_coefficient(getParam<Real>("rate_coefficient")),
    _constant_gas_water_mass_fraction(getParam<Real>("gas_water_mass_fraction_limit")),
    _minimum_gas_saturation(getParam<Real>("minimum_gas_saturation")),
    _minimum_gas_co2_mass_fraction(getParam<Real>("minimum_gas_co2_mass_fraction")),
    _use_eos_limit(isParamValid("fluid_state")),
    _fluid_state(_use_eos_limit ? &getUserObject<ImpresKinBrineCO2>("fluid_state") : nullptr),
    _source_sign(getParam<Real>("source_sign")),
    _t_c2k(getParam<MooseEnum>("temperature_unit") == 0 ? 0.0 : 273.15),
    _porosity_old(getMaterialPropertyOld<Real>("PorousFlow_porosity_nodal")),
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

  if (_co2_component >= _dictator.numComponents())
    paramError("co2_component",
               "The CO2 component index must be less than the number of components");

  if (!_use_eos_limit && _constant_gas_water_mass_fraction <= 0.0)
    paramError("gas_water_mass_fraction_limit",
               "Provide either a positive constant gas_water_mass_fraction_limit or fluid_state");
}

Real
ImpresKinKineticWaterEvaporation::computeQpResidual()
{
  const Real source =
      _porosity_old[_i] * _saturation[_i][_liquid_phase] * _density[_i][_liquid_phase] * rate();

  return -_source_sign * _test[_i][_qp] * source;
}

Real
ImpresKinKineticWaterEvaporation::computeQpJacobian()
{
  if (_dictator.notPorousFlowVariable(_var.number()))
    return 0.0;

  return computeQpJac(_dictator.porousFlowVariableNum(_var.number()));
}

Real
ImpresKinKineticWaterEvaporation::computeQpOffDiagJacobian(unsigned int jvar)
{
  if (_dictator.notPorousFlowVariable(jvar))
    return 0.0;

  return computeQpJac(_dictator.porousFlowVariableNum(jvar));
}

Real
ImpresKinKineticWaterEvaporation::computeQpJac(unsigned int pvar)
{
  if (_i != _j)
    return 0.0;

  const Real q = rate();
  const Real limit = equilibriumGasWaterMassFraction();
  const Real undersaturation = limit - _mass_frac[_i][_gas_phase][_water_component];
  const Real drive = std::max(undersaturation, 0.0);
  const Real co2_presence = co2PresenceFactor();
  Real dq = 0.0;

  if (undersaturation > 0.0)
    dq = _rate_coefficient *
         (-_dmass_frac_dvar[_i][_gas_phase][_water_component][pvar] * co2_presence +
          drive * dCo2PresenceFactorDVar(pvar));

  const Real storage = _saturation[_i][_liquid_phase] * _density[_i][_liquid_phase];
  const Real dstorage = _dsaturation_dvar[_i][_liquid_phase][pvar] * _density[_i][_liquid_phase] +
                        _saturation[_i][_liquid_phase] * _ddensity_dvar[_i][_liquid_phase][pvar];

  return -_source_sign * _test[_i][_qp] * _porosity_old[_i] * (dstorage * q + storage * dq);
}

Real
ImpresKinKineticWaterEvaporation::rate() const
{
  return _rate_coefficient *
         std::max(equilibriumGasWaterMassFraction() - _mass_frac[_i][_gas_phase][_water_component],
                  0.0) *
         co2PresenceFactor();
}

Real
ImpresKinKineticWaterEvaporation::co2PresenceFactor() const
{
  const Real gas_saturation_factor =
      std::max(_saturation[_i][_gas_phase] - _minimum_gas_saturation, 0.0) /
      (1.0 - _minimum_gas_saturation);
  const Real gas_co2_factor =
      std::max(_mass_frac[_i][_gas_phase][_co2_component] - _minimum_gas_co2_mass_fraction, 0.0) /
      (1.0 - _minimum_gas_co2_mass_fraction);

  return gas_saturation_factor * gas_co2_factor;
}

Real
ImpresKinKineticWaterEvaporation::dCo2PresenceFactorDVar(unsigned int pvar) const
{
  const Real gas_saturation_factor =
      std::max(_saturation[_i][_gas_phase] - _minimum_gas_saturation, 0.0) /
      (1.0 - _minimum_gas_saturation);
  const Real gas_co2_factor =
      std::max(_mass_frac[_i][_gas_phase][_co2_component] - _minimum_gas_co2_mass_fraction, 0.0) /
      (1.0 - _minimum_gas_co2_mass_fraction);

  const Real dgas_saturation_factor =
      _saturation[_i][_gas_phase] > _minimum_gas_saturation
          ? _dsaturation_dvar[_i][_gas_phase][pvar] / (1.0 - _minimum_gas_saturation)
          : 0.0;
  const Real dgas_co2_factor =
      _mass_frac[_i][_gas_phase][_co2_component] > _minimum_gas_co2_mass_fraction
          ? _dmass_frac_dvar[_i][_gas_phase][_co2_component][pvar] /
                (1.0 - _minimum_gas_co2_mass_fraction)
          : 0.0;

  return dgas_saturation_factor * gas_co2_factor + gas_saturation_factor * dgas_co2_factor;
}

Real
ImpresKinKineticWaterEvaporation::equilibriumGasWaterMassFraction() const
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
ImpresKinKineticWaterEvaporation::xnacl() const
{
  return _is_xnacl_nodal ? _xnacl[_i] : _xnacl[_qp];
}
