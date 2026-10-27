//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "ImpresKinPorosityCurrentMineral.h"

/**
 * Current-mineral porosity with a fully assembled derivative with respect to kinetic solid halite.
 *
 * The current mineral property is supplied by ImpresKinKineticHaliteVolumeFraction, so
 *
 *   c_halite = max(solid_salt, 0) / halite_density.
 *
 * This class adds its derivative to the standard PorousFlow porosity derivative arrays. The
 * solid_salt variable must therefore be listed in the PorousFlowDictator.
 */
class ImpresKinPorosityCurrentKineticHalite : public ImpresKinPorosityCurrentMineral
{
public:
  static InputParameters validParams();

  ImpresKinPorosityCurrentKineticHalite(const InputParameters & parameters);

protected:
  virtual Real datNegInfinityQp(unsigned int pvar) const override;
  virtual Real datZeroQp(unsigned int pvar) const override;

  Real dCurrentHaliteDVar(unsigned int pvar) const;

  /// Density used by the matching kinetic-halite volume-fraction material
  const Real _halite_density;

  /// Whether solid_salt is nodal
  const bool _is_solid_salt_nodal;

  /// Solid halite mass per unit bulk volume
  const VariableValue & _solid_salt;

  /// PorousFlow variable index of solid_salt
  const unsigned int _solid_salt_pvar;
};
