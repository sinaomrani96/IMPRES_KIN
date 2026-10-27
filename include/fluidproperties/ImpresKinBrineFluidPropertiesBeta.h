#pragma once

#include "BrineFluidProperties.h"

/**
 * Brine fluid properties with additional halite solubility correlations.
 *
 * This class inherits BrineFluidProperties for all existing brine properties. The added behavior
 * is limited to pressure-dependent halite solubility helpers and direct halite properties.
 */
class ImpresKinBrineFluidPropertiesBeta : public BrineFluidProperties
{
public:
  static InputParameters validParams();

  ImpresKinBrineFluidPropertiesBeta(const InputParameters & parameters);

  virtual std::string fluidName() const override;

  /// Halite solubility in liquid water as a NaCl mass fraction.
  Real haliteSolubilityWater(Real temperature, Real pressure) const;

  /// Halite solubility in saturated water vapor as a NaCl mass fraction.
  Real haliteSolubilityGas(Real temperature, Real pressure) const;

  /// Halite density delegated to the NaCl fluid-properties object.
  Real halite_rho_from_p_T(Real pressure, Real temperature) const;
  ADReal halite_rho_from_p_T(const ADReal & pressure, const ADReal & temperature) const;

  /// Halite enthalpy delegated to the NaCl fluid-properties object.
  Real halite_h_from_p_T(Real pressure, Real temperature) const;
  ADReal halite_h_from_p_T(const ADReal & pressure, const ADReal & temperature) const;

protected:
  const Real _alpha;
  const Real _gas_solubility_exponent;
  const Real _gas_saturation_mass_fraction;
  const Real _gas_saturation_pressure;
  const Real _triple_temperature;
  const Real _triple_pressure;
};
