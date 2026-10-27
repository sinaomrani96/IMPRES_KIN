//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "PorousFlowPorosity.h"

/**
 * Porosity calculated using the current equilibrium-mineral volume fraction.
 *
 * This opt-in variant is intended to test the effect of removing the lag in the
 * equilibrium-mineral contribution without changing PorousFlowPorosity.
 */
class ImpresKinPorosityCurrentMineral : public PorousFlowPorosity
{
public:
  static InputParameters validParams();

  ImpresKinPorosityCurrentMineral(const InputParameters & parameters);

protected:
  virtual Real atNegInfinityQp() const override;
  virtual Real atZeroQp() const override;

  /// Current equilibrium-mineral volume fraction
  const MaterialProperty<Real> * const _equilibrium_mineral;
};
