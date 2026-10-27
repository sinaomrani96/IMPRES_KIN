//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html

#pragma once

#include "MassLumpedTimeDerivative.h"

/**
 * Lumped time derivative of the explicit kinetic solid-halite mass concentration.
 *
 * The variable is solid_salt in kg halite / m^3 bulk porous medium. Therefore this kernel is the
 * kinetic counterpart of PorousFlowPrecipitateMassTimeDerivative without a halite-density
 * conversion: solid_salt already equals rho_halite * c_halite. Nodal mass lumping is consistent
 * with ImpresKinKineticSaltPrecipitation and PorousFlowMassTimeDerivative.
 */
class ImpresKinKineticPrecipitateMassTimeDerivative : public MassLumpedTimeDerivative
{
public:
  static InputParameters validParams();

  ImpresKinKineticPrecipitateMassTimeDerivative(const InputParameters & parameters);
};
