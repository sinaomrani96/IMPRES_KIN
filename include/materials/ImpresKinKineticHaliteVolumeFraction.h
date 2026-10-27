//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "PorousFlowMaterialVectorBase.h"

/**
 * Converts immobile solid halite mass per bulk volume into a bulk halite volume fraction.
 *
 * The property is
 *
 *   c_halite = solid_salt / halite_density,
 *
 * with units m^3 halite / m^3 bulk porous medium.
 */
class ImpresKinKineticHaliteVolumeFraction : public PorousFlowMaterialVectorBase
{
public:
  static InputParameters validParams();

  ImpresKinKineticHaliteVolumeFraction(const InputParameters & parameters);

protected:
  virtual void initQpStatefulProperties() override;
  virtual void computeQpProperties() override;

  /// Density of solid halite (kg/m^3)
  const Real _halite_density;

  /// Whether the coupled solid-salt variable is nodal
  const bool _is_solid_salt_nodal;

  /// Immobile solid halite mass (kg/m^3 bulk porous medium)
  const VariableValue & _solid_salt;

  /// Solid halite volume fraction (m^3 halite / m^3 bulk porous medium)
  MaterialProperty<Real> & _halite_volume_fraction;
};
