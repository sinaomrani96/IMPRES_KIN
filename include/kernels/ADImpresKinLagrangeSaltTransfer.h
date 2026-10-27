//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "ADKernel.h"

/** Applies one AD side of the equal-and-opposite dissolved/solid salt transfer. */
class ADImpresKinLagrangeSaltTransfer : public ADKernel
{
public:
  static InputParameters validParams();
  ADImpresKinLagrangeSaltTransfer(const InputParameters & parameters);

protected:
  ADReal computeQpResidual() override;

  const ADVariableValue & _transfer_rate;
  const Real _source_sign;
};
