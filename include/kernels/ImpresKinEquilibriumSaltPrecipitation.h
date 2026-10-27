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
 * Conservative equilibrium transfer between dissolved and solid salt.
 *
 * The signed salt mass transferred to solid during one timestep is
 *
 *   delta_m = max(m_dissolved_old - phi * S_liquid * rho_liquid * X_solubility,
 *                 -m_solid_old).
 *
 * The source rate is E = delta_m / dt. Positive E precipitates excess dissolved salt, while
 * negative E dissolves solid salt. The lower bound ensures that dissolution cannot consume more
 * solid salt than was available at the start of the timestep.
 *
 * Use source_sign = -1 in the dissolved-salt equation and source_sign = 1 in the solid-salt
 * equation. The two equations then receive equal and opposite transfers, conserving total salt.
 */
class ImpresKinEquilibriumSaltPrecipitation : public TimeKernel
{
public:
  static InputParameters validParams();

  ImpresKinEquilibriumSaltPrecipitation(const InputParameters & parameters);

protected:
  virtual Real computeQpResidual() override;
  virtual Real computeQpJacobian() override;
  virtual Real computeQpOffDiagJacobian(unsigned int jvar) override;

  Real oldXnacl() const;
  Real oldSolidSalt() const;
  Real solubility() const;
  Real dSolubilityDTemperature() const;
  Real oldDissolvedSaltMass() const;
  Real requestedMassTransfer() const;
  Real transfer() const;
  Real dTransfer(unsigned int pvar) const;
  Real computeQpJac(unsigned int pvar) const;

  const PorousFlowDictator & _dictator;
  const unsigned int _liquid_phase;
  const Real _constant_solubility;
  const bool _use_eos_solubility;
  const BrineFluidProperties * const _brine_fp;
  const Real _source_sign;
  const Real _t_c2k;

  const MaterialProperty<Real> & _porosity;
  const MaterialProperty<Real> & _porosity_old;
  const MaterialProperty<std::vector<Real>> & _dporosity_dvar;
  const MaterialProperty<std::vector<Real>> & _saturation;
  const MaterialProperty<std::vector<Real>> & _saturation_old;
  const MaterialProperty<std::vector<std::vector<Real>>> & _dsaturation_dvar;
  const MaterialProperty<std::vector<Real>> & _density;
  const MaterialProperty<std::vector<Real>> & _density_old;
  const MaterialProperty<std::vector<std::vector<Real>>> & _ddensity_dvar;
  const MaterialProperty<Real> & _temperature;
  const MaterialProperty<std::vector<Real>> & _dtemperature_dvar;

  const bool _is_xnacl_nodal;
  const VariableValue & _xnacl_old;
  const unsigned int _xnacl_varnum;

  const bool _is_solid_salt_nodal;
  const VariableValue & _solid_salt_old;
  const unsigned int _solid_salt_varnum;
};
