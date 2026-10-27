#include "ImpresKinBrineFluidPropertiesBeta.h"

#include <array>
#include <cmath>

registerMooseObject("ImpresKinApp", ImpresKinBrineFluidPropertiesBeta);

InputParameters
ImpresKinBrineFluidPropertiesBeta::validParams()
{
  InputParameters params = BrineFluidProperties::validParams();
  params.addParam<Real>("alpha", 2.47260e-2, "Driesner pressure correction coefficient");
  params.addParam<Real>(
      "gas_solubility_exponent",
      6.5,
      "Palliser and McKibbin pressure exponent for halite solubility in saturated vapor");
  params.addParam<Real>(
      "gas_saturation_mass_fraction", 1.0, "Halite mass fraction in halite-saturated gas");
  params.addParam<Real>("gas_saturation_pressure",
                        400.0,
                        "Saturation pressure for the gas-phase correlation, in bar");
  params.addParam<Real>("triple_temperature",
                        1073.85,
                        "H2O-NaCl critical endpoint temperature for the liquid correlation, in K");
  params.addParam<Real>("triple_pressure",
                        50.0,
                        "H2O-NaCl critical endpoint pressure for the liquid correlation, in bar");
  params.addClassDescription("Brine fluid properties with additional halite solubility "
                             "correlations for liquid water and saturated water vapor");
  return params;
}

ImpresKinBrineFluidPropertiesBeta::ImpresKinBrineFluidPropertiesBeta(
    const InputParameters & parameters)
  : BrineFluidProperties(parameters),
    _alpha(getParam<Real>("alpha")),
    _gas_solubility_exponent(getParam<Real>("gas_solubility_exponent")),
    _gas_saturation_mass_fraction(getParam<Real>("gas_saturation_mass_fraction")),
    _gas_saturation_pressure(getParam<Real>("gas_saturation_pressure")),
    _triple_temperature(getParam<Real>("triple_temperature")),
    _triple_pressure(getParam<Real>("triple_pressure"))
{
}

std::string
ImpresKinBrineFluidPropertiesBeta::fluidName() const
{
  return "brine";
}

Real
ImpresKinBrineFluidPropertiesBeta::haliteSolubilityWater(Real temperature, Real pressure) const
{
  const Real tc = temperature - _T_c2k;
  const Real triple_tc = _triple_temperature - _T_c2k;
  const Real pbar = pressure * 1.0e-5;
  const Real pbar2 = pbar * pbar;
  const Real t_hm = triple_tc + _alpha * (pbar - _triple_pressure);

  if (t_hm == 0.0)
    mooseError("ImpresKinBrineFluidPropertiesBeta: liquid halite solubility denominator is zero");

  const std::array<Real, 6> e = {0.0989944 + 3.30796e-6 * pbar - 4.71759e-10 * pbar2,
                                 0.00947257 - 8.66460e-6 * pbar + 1.69417e-9 * pbar2,
                                 0.610863 - 1.51716e-5 * pbar + 1.19290e-8 * pbar2,
                                 -1.64994 + 2.03441e-4 * pbar - 6.46015e-8 * pbar2,
                                 3.36474 - 1.54023e-4 * pbar + 8.17048e-8 * pbar2,
                                 0.0};
  const Real e5 = 1.0 - e[0] - e[1] - e[2] - e[3] - e[4];

  const Real scaled_temperature = tc / t_hm;
  Real solubility = 0.0;
  Real temperature_power = 1.0;
  for (std::size_t i = 0; i < e.size(); ++i)
  {
    solubility += (i == e.size() - 1 ? e5 : e[i]) * temperature_power;
    temperature_power *= scaled_temperature;
  }

  return solubility;
}

Real
ImpresKinBrineFluidPropertiesBeta::haliteSolubilityGas(Real, Real pressure) const
{
  if (_gas_saturation_pressure == 0.0)
    mooseError("ImpresKinBrineFluidPropertiesBeta: gas_saturation_pressure must be nonzero");

  const Real pbar = pressure * 1.0e-5;
  return _gas_saturation_mass_fraction *
         std::pow(pbar / _gas_saturation_pressure, _gas_solubility_exponent);
}

Real
ImpresKinBrineFluidPropertiesBeta::halite_rho_from_p_T(Real pressure, Real temperature) const
{
  return _nacl_fp->rho_from_p_T(pressure, temperature);
}

ADReal
ImpresKinBrineFluidPropertiesBeta::halite_rho_from_p_T(const ADReal & pressure,
                                                       const ADReal & temperature) const
{
  Real rho, drho_dp, drho_dT;
  _nacl_fp->rho_from_p_T(pressure.value(), temperature.value(), rho, drho_dp, drho_dT);

  ADReal halite_density = rho;
  halite_density.derivatives() =
      pressure.derivatives() * drho_dp + temperature.derivatives() * drho_dT;
  return halite_density;
}

Real
ImpresKinBrineFluidPropertiesBeta::halite_h_from_p_T(Real pressure, Real temperature) const
{
  return _nacl_fp->h_from_p_T(pressure, temperature);
}

ADReal
ImpresKinBrineFluidPropertiesBeta::halite_h_from_p_T(const ADReal & pressure,
                                                     const ADReal & temperature) const
{
  Real h, dh_dp, dh_dT;
  _nacl_fp->h_from_p_T(pressure.value(), temperature.value(), h, dh_dp, dh_dT);

  ADReal halite_enthalpy = h;
  halite_enthalpy.derivatives() =
      pressure.derivatives() * dh_dp + temperature.derivatives() * dh_dT;
  return halite_enthalpy;
}
