//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, see LICENSE for details

#pragma once

#include "Kernel.h"
#include "PorousFlowDictator.h"

class BrineFluidProperties;

/**
 * Enforces instantaneous halite equilibrium using a complementarity equation.
 *
 * With a = solid_salt / solid_scale and
 * b = (X_solubility - X_NaCl) / mass_fraction_scale, the equation
 *
 *   sqrt(a^2 + b^2) - a - b = 0
 *
 * means a >= 0, b >= 0 and a*b = 0. Hence solid salt implies saturated brine,
 * while undersaturated brine is allowed only after all solid has dissolved.
 */
class ImpresKinLagrangeSaltEquilibrium : public Kernel
{
public:
  static InputParameters validParams();

  ImpresKinLagrangeSaltEquilibrium(const InputParameters & parameters);

protected:
  virtual Real computeQpResidual() override;
  virtual Real computeQpJacobian() override;
  virtual Real computeQpOffDiagJacobian(unsigned int jvar) override;

  Real solubility() const;
  Real dSolubilityDTemperature() const;
  void fischerBurmeister(Real & value, Real & derivative_a, Real & derivative_b) const;

  const PorousFlowDictator & _dictator;
  const Real _constant_solubility;
  const bool _use_eos_solubility;
  const BrineFluidProperties * const _brine_fp;
  const Real _t_c2k;

  const MaterialProperty<Real> & _temperature;
  const MaterialProperty<std::vector<Real>> & _dtemperature_dvar;

  const VariableValue & _xnacl;
  const unsigned int _xnacl_varnum;
  const VariableValue & _solid_salt;
  const unsigned int _solid_salt_varnum;

  const Real _solid_scale;
  const Real _mass_fraction_scale;
  const Real _smoothing;
};
