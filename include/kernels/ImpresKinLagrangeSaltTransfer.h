//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, see LICENSE for details

#pragma once

#include "Kernel.h"

/**
 * Adds a solved salt-transfer rate to a component or solid mass balance.
 *
 * Use source_sign = -1 in the dissolved-salt equation and source_sign = 1 in the
 * solid-salt equation. The two instances are therefore exactly conservative.
 */
class ImpresKinLagrangeSaltTransfer : public Kernel
{
public:
  static InputParameters validParams();

  ImpresKinLagrangeSaltTransfer(const InputParameters & parameters);

protected:
  virtual Real computeQpResidual() override;
  virtual Real computeQpJacobian() override;
  virtual Real computeQpOffDiagJacobian(unsigned int jvar) override;

  const VariableValue & _transfer_rate;
  const unsigned int _transfer_rate_var;
  const Real _source_sign;
};
