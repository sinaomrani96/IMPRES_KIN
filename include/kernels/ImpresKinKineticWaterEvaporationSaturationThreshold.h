#pragma once

#include "ImpresKinKineticWaterEvaporation.h"

/**
 * One-way kinetic water evaporation activated by a gas-saturation threshold.
 *
 * The rate law is
 *
 *   Q = k * a(S_g) * max(Y_eq - Y_h2o, 0),
 *
 * where a is zero below minimum_gas_saturation, transitions smoothly to one over
 * gas_saturation_transition_width, and remains one at higher gas saturation.
 */
class ImpresKinKineticWaterEvaporationSaturationThreshold : public ImpresKinKineticWaterEvaporation
{
public:
  static InputParameters validParams();

  ImpresKinKineticWaterEvaporationSaturationThreshold(const InputParameters & parameters);

protected:
  virtual Real computeQpResidual() override;
  virtual Real computeQpJacobian() override;
  virtual Real computeQpOffDiagJacobian(unsigned int jvar) override;

  struct SmoothStep
  {
    Real value;
    Real derivative;
  };

  SmoothStep thresholdActivity() const;
  Real thresholdRate() const;
  Real computeQpThresholdJac(unsigned int pvar) const;

  const Real _gas_saturation_transition_width;
};
