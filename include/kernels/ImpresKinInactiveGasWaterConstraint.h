//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, see LICENSE for details

#pragma once

#include "ImpresKinEquilibriumWaterEvaporation.h"

/**
 * Preserves gas-water mass fraction while gas saturation is inactive.
 *
 * This supplies the gas-water equation with a nonsingular algebraic row when gas storage and flux
 * vanish. Below the threshold it constrains the current value to its old value. Above the threshold
 * a ImpresKinLagrangeWaterEquilibrium object enforces equilibrium instead.
 */
class ImpresKinInactiveGasWaterConstraint : public ImpresKinEquilibriumWaterEvaporation
{
public:
  static InputParameters validParams();

  ImpresKinInactiveGasWaterConstraint(const InputParameters & parameters);

protected:
  virtual Real computeQpResidual() override;
  virtual Real computeQpJacobian() override;
  virtual Real computeQpOffDiagJacobian(unsigned int jvar) override;

  const MaterialProperty<std::vector<std::vector<Real>>> & _mass_frac_old_inactive;
};
