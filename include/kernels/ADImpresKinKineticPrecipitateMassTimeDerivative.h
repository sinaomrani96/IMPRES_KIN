//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "ADTimeKernel.h"

/**
 * AD nodally lumped time derivative of kinetic solid-halite mass per bulk volume.
 */
class ADImpresKinKineticPrecipitateMassTimeDerivative : public ADTimeKernel
{
public:
  static InputParameters validParams();
  ADImpresKinKineticPrecipitateMassTimeDerivative(const InputParameters & parameters);

protected:
  ADReal computeQpResidual() override;

  const MooseArray<ADReal> & _u_dot_nodal;
};
