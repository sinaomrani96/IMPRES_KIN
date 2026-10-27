//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "TimeKernel.h"
#include "PorousFlowDictator.h"

class BrineFluidProperties;

/**
 * Smooth kinetic salt precipitation with current porosity and fully coupled solid halite.
 *
 * Both xnacl and solid_salt must be PorousFlow variables. This allows the current-porosity
 * derivative with respect to solid_salt to propagate through this reaction and through the
 * standard PorousFlow storage and transport kernels.
 */
class ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity : public TimeKernel
{
public:
  static InputParameters validParams();

  ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity(const InputParameters & parameters);

protected:
  virtual Real computeQpResidual() override;
  virtual Real computeQpJacobian() override;
  virtual Real computeQpOffDiagJacobian(unsigned int jvar) override;

  Real xnacl() const;
  Real solidSalt() const;
  Real solubility() const;
  Real dSolubilityDTemperature() const;
  Real smoothPositive(Real value, Real width) const;
  Real dSmoothPositive(Real value, Real width) const;
  Real precipitationRate() const;
  Real dissolutionRate() const;
  Real netTransfer() const;
  Real computeQpCoupledJac(unsigned int pvar) const;

  const PorousFlowDictator & _dictator;
  const unsigned int _liquid_phase;
  const Real _rate_coefficient;
  const Real _dissolution_rate_coefficient;
  const Real _constant_solubility;
  const bool _use_eos_solubility;
  const BrineFluidProperties * const _brine_fp;
  const Real _source_sign;
  const Real _t_c2k;
  const Real _mass_fraction_smoothing_width;
  const Real _solid_salt_smoothing_width;

  const MaterialProperty<Real> & _current_porosity;
  const MaterialProperty<std::vector<Real>> & _dcurrent_porosity_dvar;
  const MaterialProperty<std::vector<Real>> & _saturation;
  const MaterialProperty<std::vector<std::vector<Real>>> & _dsaturation_dvar;
  const MaterialProperty<std::vector<Real>> & _density;
  const MaterialProperty<std::vector<std::vector<Real>>> & _ddensity_dvar;
  const MaterialProperty<Real> & _temperature;
  const MaterialProperty<std::vector<Real>> & _dtemperature_dvar;

  const bool _is_xnacl_nodal;
  const VariableValue & _xnacl;
  const unsigned int _xvar;

  const bool _is_solid_salt_nodal;
  const VariableValue & _solid_salt;
  const unsigned int _solid_salt_pvar;
};
