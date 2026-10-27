//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "FVTimeKernel.h"

/** FV/AD conservative time derivative of solid salt mass per bulk volume. */
class FVImpresKinKineticPrecipitateMassTimeDerivative : public FVTimeKernel
{
public:
  static InputParameters validParams();
  FVImpresKinKineticPrecipitateMassTimeDerivative(const InputParameters & parameters);
};
