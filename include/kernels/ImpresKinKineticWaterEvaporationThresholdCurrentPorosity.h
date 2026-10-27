#pragma once

#include "ImpresKinKineticWaterEvaporation.h"

/**
 * Kinetic water evaporation with hard gas-saturation activation and current porosity.
 *
 * The kinetic rate is
 *
 *   Q = k * max(Yh2O_max - Yh2O_gas, 0), for S_gas > S_gas_min,
 *   Q = 0, otherwise.
 *
 * The dimensional source magnitude is phi * S_liq * rho_liq * Q.
 */
class ImpresKinKineticWaterEvaporationThresholdCurrentPorosity
  : public ImpresKinKineticWaterEvaporation
{
public:
  static InputParameters validParams();

  ImpresKinKineticWaterEvaporationThresholdCurrentPorosity(const InputParameters & parameters);

protected:
  virtual Real computeQpResidual() override;
  virtual Real computeQpJacobian() override;
  virtual Real computeQpOffDiagJacobian(unsigned int jvar) override;

  bool thresholdActive() const;
  Real thresholdRate() const;
  Real computeQpThresholdCurrentPorosityJac(unsigned int pvar);

  /// Current nodal porosity
  const MaterialProperty<Real> & _current_porosity;

  /// Derivative of current nodal porosity with respect to PorousFlow variables
  const MaterialProperty<std::vector<Real>> & _dcurrent_porosity_dvar;
};
