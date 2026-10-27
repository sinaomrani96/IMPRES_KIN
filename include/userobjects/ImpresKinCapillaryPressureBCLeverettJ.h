//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html

#pragma once

#include "PorousFlowCapillaryPressureBC.h"

/**
 * Brooks-Corey capillary pressure scaled using the Leverett-J function.
 */
class ImpresKinCapillaryPressureBCLeverettJ : public PorousFlowCapillaryPressureBC
{
public:
  static InputParameters validParams();

  ImpresKinCapillaryPressureBCLeverettJ(const InputParameters & parameters);

  virtual Real capillaryPressureCurve(Real saturation, unsigned qp = 0) const override;
  virtual Real dCapillaryPressureCurve(Real saturation, unsigned qp = 0) const override;
  virtual Real d2CapillaryPressureCurve(Real saturation, unsigned qp = 0) const override;

  virtual Real effectiveSaturation(Real pc, unsigned qp = 0) const override;
  virtual Real dEffectiveSaturation(Real pc, unsigned qp = 0) const override;
  virtual Real d2EffectiveSaturation(Real pc, unsigned qp = 0) const override;

protected:
  /// Computes sigma_s / sigma * sqrt(K * phi_s / (K_s * phi)) at a quadrature point
  Real leverettScale(unsigned qp) const;

  /// Interfacial tension before salt precipitation
  const Real _interfacial_tension_zero;
  /// Interfacial tension after salt precipitation
  const Real _interfacial_tension;
  /// Porosity before salt precipitation
  const Real _porosity_zero;
  /// Porosity from the previous converged timestep
  const MaterialProperty<Real> & _porosity;
  /// Permeability before salt precipitation
  const Real _perm_zero;
  /// Most recently computed permeability, with reference permeability used during initialization
  const MaterialProperty<RealTensorValue> & _perm;
};
