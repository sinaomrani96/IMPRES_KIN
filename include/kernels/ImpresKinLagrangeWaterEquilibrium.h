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
 * Lagrange-multiplier constraint for instantaneous gas-water equilibrium.
 *
 * The kernel variable is the water-transfer rate. Above the strict gas-saturation threshold, this
 * equation constrains the gas-water mass fraction to equilibrium and the two component balances
 * determine the transfer rate. At or below the threshold, this equation constrains the transfer
 * rate to zero.
 */
class ImpresKinLagrangeWaterEquilibrium : public ImpresKinEquilibriumWaterEvaporation
{
public:
  static InputParameters validParams();

  ImpresKinLagrangeWaterEquilibrium(const InputParameters & parameters);

protected:
  virtual Real computeQpResidual() override;
  virtual Real computeQpJacobian() override;
  virtual Real computeQpOffDiagJacobian(unsigned int jvar) override;
};
