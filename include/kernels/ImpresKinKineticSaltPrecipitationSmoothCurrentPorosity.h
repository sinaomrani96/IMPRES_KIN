//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "ImpresKinKineticSaltPrecipitationCurrentPorosity.h"

/**
 * Kinetic salt precipitation and dissolution with C1-smoothed activation switches.
 *
 * The one-sided smoothing is exactly zero on the inactive side and exactly recovers max(x, 0)
 * above the selected transition width. Consequently, no salt transfer is introduced at exact
 * equilibrium or when no solid salt is present.
 */
class ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity
  : public ImpresKinKineticSaltPrecipitationCurrentPorosity
{
public:
  static InputParameters validParams();

  ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity(const InputParameters & parameters);

protected:
  virtual Real computeQpResidual() override;
  virtual Real computeQpJacobian() override;
  virtual Real computeQpOffDiagJacobian(unsigned int jvar) override;

  Real smoothPositive(Real value, Real width) const;
  Real dSmoothPositive(Real value, Real width) const;
  Real smoothPrecipitationRate() const;
  Real smoothDissolutionRate() const;
  Real smoothNetTransfer() const;
  Real computeQpSmoothJac(unsigned int pvar) const;
  Real computeQpSmoothSolidSaltJac() const;

  /// Width of the C1 transition in NaCl mass fraction
  const Real _mass_fraction_smoothing_width;

  /// Width of the C1 transition in solid-salt mass per bulk volume
  const Real _solid_salt_smoothing_width;

  /// Derivative of current porosity with respect to solid-salt mass per bulk volume
  const Real _dcurrent_porosity_dsolid_salt;
};
