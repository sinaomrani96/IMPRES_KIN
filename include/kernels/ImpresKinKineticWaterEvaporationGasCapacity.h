#pragma once

#include "ImpresKinKineticWaterEvaporationCurrentPorosity.h"

/**
 * One-way kinetic water evaporation scaled by the gas-phase storage capacity.
 *
 * The signed physical transfer is
 *
 *   E = phi * S_g * rho_g * k * a_g(S_g) * a_l(S_l) * max(Y_eq - Y, 0),
 *
 * where the phase-availability functions are smooth cubic steps.  Consequently, away from
 * phase-appearance transitions, k is the inverse relaxation time of the gas water mass fraction.
 * The transfer is zero at and above equilibrium; this object never models condensation.
 */
class ImpresKinKineticWaterEvaporationGasCapacity
  : public ImpresKinKineticWaterEvaporationCurrentPorosity
{
public:
  static InputParameters validParams();

  ImpresKinKineticWaterEvaporationGasCapacity(const InputParameters & parameters);

protected:
  virtual Real computeQpResidual() override;
  virtual Real computeQpJacobian() override;
  virtual Real computeQpOffDiagJacobian(unsigned int jvar) override;

  struct SmoothStep
  {
    Real value;
    Real derivative;
  };

  SmoothStep phaseAvailability(Real saturation, Real minimum, Real width) const;
  void equilibriumData(unsigned int pvar, Real & value, Real & derivative) const;
  Real transfer() const;
  Real dTransfer(unsigned int pvar) const;
  Real computeQpGasCapacityJac(unsigned int pvar) const;

  const Real _gas_saturation_transition_width;
  const Real _minimum_liquid_saturation;
  const Real _liquid_saturation_transition_width;

  const MaterialProperty<std::vector<std::vector<Real>>> & _dporepressure_dvar;
  const MaterialProperty<std::vector<Real>> & _dtemperature_dvar;

  const bool _xnacl_is_porflow_var;
  const unsigned int _xvar;
};
