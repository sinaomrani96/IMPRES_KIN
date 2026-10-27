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
 * AD current-step porosity reduction by kinetic solid halite.
 *
 * This is the AD counterpart of the chemical-equilibrium/current-kinetic-halite configuration of
 * ImpresKinPorosityCurrentKineticHalite.  Porosity zero is deliberately a constant-monomial
 * value, while solid_salt carries the AD dependence.
 */
class ADImpresKinPorosityCurrentKineticHalite : public ADPorousFlowPorosityBase
{
public:
  static InputParameters validParams();
  ADImpresKinPorosityCurrentKineticHalite(const InputParameters & parameters);

protected:
  void initQpStatefulProperties() override;
  void computeQpProperties() override;
  ADReal currentPorosity() const;

  const VariableValue & _porosity_zero;
  const bool _chemical_equilibrium;
  const Real _equilibrium_weight;
  const Real _equilibrium_reference;
  const Real _halite_density;
  const bool _is_solid_salt_nodal;
  const ADVariableValue & _solid_salt;
  const Real _porosity_min;
  const Real _zero_modifier;
};
