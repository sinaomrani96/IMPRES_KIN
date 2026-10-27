#pragma once

#include "ImpresKinKineticWaterEvaporation.h"

/**
 * Kinetic water evaporation source/sink term using current porosity.
 *
 * This class retains the rate law of ImpresKinKineticWaterEvaporation, but its dimensional
 * source magnitude is
 *
 *   phi * S_liq * rho_liq * Q
 *
 * instead of using old porosity.
 */
class ImpresKinKineticWaterEvaporationCurrentPorosity : public ImpresKinKineticWaterEvaporation
{
public:
  static InputParameters validParams();

  ImpresKinKineticWaterEvaporationCurrentPorosity(const InputParameters & parameters);

protected:
  virtual Real computeQpResidual() override;
  virtual Real computeQpJacobian() override;
  virtual Real computeQpOffDiagJacobian(unsigned int jvar) override;

  Real computeQpCurrentPorosityJac(unsigned int pvar);

  /// Current nodal porosity
  const MaterialProperty<Real> & _current_porosity;

  /// Derivative of current nodal porosity with respect to PorousFlow variables
  const MaterialProperty<std::vector<Real>> & _dcurrent_porosity_dvar;
};
