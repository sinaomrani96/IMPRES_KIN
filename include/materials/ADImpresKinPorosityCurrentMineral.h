//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "PorousFlowPorosityBase.h"

/**
 * AD porosity reduced by a current equilibrium-mineral volume fraction.
 *
 * This is the AD counterpart of the equilibrium-mineral-only configuration of
 * ImpresKinPorosityCurrentMineral.
 */
class ADImpresKinPorosityCurrentMineral : public ADPorousFlowPorosityBase
{
public:
  static InputParameters validParams();
  ADImpresKinPorosityCurrentMineral(const InputParameters & parameters);

protected:
  void initQpStatefulProperties() override;
  void computeQpProperties() override;
  ADReal currentPorosity() const;

  const VariableValue & _porosity_zero;
  const bool _chemical_equilibrium;
  const Real _equilibrium_weight;
  const Real _equilibrium_reference;
  const ADMaterialProperty<Real> * const _equilibrium_mineral;
  const Real _porosity_min;
  const Real _zero_modifier;
};
