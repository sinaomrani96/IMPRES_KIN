//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "PorousFlowCapillaryPressureBC.h"

/**
 * Smooth Brooks-Corey capillary pressure scaled using a lagged Leverett-J multiplier.
 *
 * Both porosity and permeability are taken from the previous converged timestep. The
 * multiplier is consequently constant during a nonlinear solve, allowing the saturation
 * derivatives to be exact without introducing unrepresented porosity/permeability couplings.
 */
class ImpresKinCapillaryPressureBCLeverettJSmoothLagged : public PorousFlowCapillaryPressureBC
{
public:
  static InputParameters validParams();

  ImpresKinCapillaryPressureBCLeverettJSmoothLagged(const InputParameters & parameters);

  virtual void initialSetup() override;

  virtual Real capillaryPressure(Real saturation, unsigned qp = 0) const override;
  virtual ADReal capillaryPressure(const ADReal & saturation, unsigned qp = 0) const override;
  virtual Real dCapillaryPressure(Real saturation, unsigned qp = 0) const override;
  virtual ADReal dCapillaryPressure(const ADReal & saturation, unsigned qp = 0) const override;
  virtual Real d2CapillaryPressure(Real saturation, unsigned qp = 0) const override;

  virtual Real effectiveSaturation(Real pc, unsigned qp = 0) const override;
  virtual Real dEffectiveSaturation(Real pc, unsigned qp = 0) const override;
  virtual Real d2EffectiveSaturation(Real pc, unsigned qp = 0) const override;

protected:
  /// Leverett-J multiplier at a quadrature point using the previous converged state
  Real leverettScale(unsigned qp) const;

  const Real _interfacial_tension_zero;
  const Real _interfacial_tension;
  const Real _porosity_zero;
  const MaterialProperty<Real> & _porosity_old;
  const Real _perm_zero;
  const MaterialProperty<RealTensorValue> & _perm_old;
};
