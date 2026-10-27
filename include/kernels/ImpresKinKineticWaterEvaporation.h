#pragma once

#include "TimeDerivative.h"
#include "PorousFlowDictator.h"

class ImpresKinBrineCO2;

/**
 * Kinetic water evaporation source/sink term.
 *
 * The rate law is
 *   Q = rate_coefficient * max(Yh2O_max - Yh2O_gas, 0)
 * and the dimensional source magnitude is
 *   phi_old * S_liq * rho_liq * Q.
 *
 * Use source_sign = 1 for a source term on the RHS and source_sign = -1 for a sink term.
 */
class ImpresKinKineticWaterEvaporation : public TimeKernel
{
public:
  static InputParameters validParams();

  ImpresKinKineticWaterEvaporation(const InputParameters & parameters);

protected:
  virtual Real computeQpResidual() override;
  virtual Real computeQpJacobian() override;
  virtual Real computeQpOffDiagJacobian(unsigned int jvar) override;

  Real xnacl() const;
  Real equilibriumGasWaterMassFraction() const;
  Real rate() const;
  Real co2PresenceFactor() const;
  Real dCo2PresenceFactorDVar(unsigned int pvar) const;
  Real computeQpJac(unsigned int pvar);

  const PorousFlowDictator & _dictator;
  const unsigned int _liquid_phase;
  const unsigned int _gas_phase;
  const unsigned int _water_component;
  const unsigned int _co2_component;
  const Real _rate_coefficient;
  const Real _constant_gas_water_mass_fraction;
  const Real _minimum_gas_saturation;
  const Real _minimum_gas_co2_mass_fraction;
  const bool _use_eos_limit;
  const ImpresKinBrineCO2 * const _fluid_state;
  const Real _source_sign;
  const Real _t_c2k;

  const MaterialProperty<Real> & _porosity_old;
  const MaterialProperty<std::vector<Real>> & _saturation;
  const MaterialProperty<std::vector<std::vector<Real>>> & _dsaturation_dvar;
  const MaterialProperty<std::vector<Real>> & _density;
  const MaterialProperty<std::vector<std::vector<Real>>> & _ddensity_dvar;
  const MaterialProperty<std::vector<Real>> & _porepressure;
  const MaterialProperty<Real> & _temperature;
  const MaterialProperty<std::vector<std::vector<Real>>> & _mass_frac;
  const MaterialProperty<std::vector<std::vector<std::vector<Real>>>> & _dmass_frac_dvar;

  const bool _is_xnacl_nodal;
  const VariableValue & _xnacl;
};
