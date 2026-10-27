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
 * AD time derivative of equilibrium precipitated halite mass in the salt balance.
 */
class ADImpresKinPrecipitateMassTimeDerivative : public ADTimeKernel
{
public:
  static InputParameters validParams();
  ADImpresKinPrecipitateMassTimeDerivative(const InputParameters & parameters);

protected:
  ADReal computeQpResidual() override;

  const Real _halite_density;
  const ADMaterialProperty<Real> & _halite_volume_fraction;
  const MaterialProperty<Real> & _halite_volume_fraction_old;
};
