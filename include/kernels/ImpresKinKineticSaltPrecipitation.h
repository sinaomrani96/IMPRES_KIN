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
 * Reversible kinetic precipitation and dissolution term for dissolved and solid salt equations.
 *
 * The precipitation rate per unit liquid mass is
 *
 *   q_p = rate_coefficient * max(xnacl - solubility, 0),
 *
 * giving the dimensional precipitation rate
 *
 *   P = phi_old * S_liquid * rho_liquid * q_p.
 *
 * Undersaturated liquid dissolves available solid salt at the rate
 *
 *   D = dissolution_rate_coefficient * solid_salt * S_liquid
 *       * max(1 - xnacl / solubility, 0).
 *
 * Use source_sign = -1 for the dissolved-salt sink and source_sign = 1 for the equal source in an
 * immobile solid-salt mass equation. Both equations receive the same net transfer P - D, so total
 * salt is conserved.
 */
class ImpresKinKineticSaltPrecipitation : public TimeKernel
{
public:
  static InputParameters validParams();

  ImpresKinKineticSaltPrecipitation(const InputParameters & parameters);

protected:
  virtual Real computeQpResidual() override;
  virtual Real computeQpJacobian() override;
  virtual Real computeQpOffDiagJacobian(unsigned int jvar) override;

  Real xnacl() const;
  Real solidSalt() const;
  Real solubility() const;
  Real dSolubilityDTemperature() const;
  Real precipitationRate() const;
  Real dissolutionRate() const;
  Real netTransfer() const;
  Real computeQpJac(unsigned int pvar) const;
  Real computeQpSolidSaltJac() const;

  const PorousFlowDictator & _dictator;
  const unsigned int _liquid_phase;
  const Real _rate_coefficient;
  const Real _dissolution_rate_coefficient;
  const Real _constant_solubility;
  const bool _use_eos_solubility;
  const BrineFluidProperties * const _brine_fp;
  const Real _source_sign;
  const Real _t_c2k;

  const MaterialProperty<Real> & _porosity_old;
  const MaterialProperty<std::vector<Real>> & _saturation;
  const MaterialProperty<std::vector<std::vector<Real>>> & _dsaturation_dvar;
  const MaterialProperty<std::vector<Real>> & _density;
  const MaterialProperty<std::vector<std::vector<Real>>> & _ddensity_dvar;
  const MaterialProperty<Real> & _temperature;
  const MaterialProperty<std::vector<Real>> & _dtemperature_dvar;

  const bool _is_xnacl_nodal;
  const VariableValue & _xnacl;
  const unsigned int _xnacl_varnum;
  const bool _xnacl_is_porflow_var;
  const unsigned int _xvar;

  const bool _is_solid_salt_nodal;
  const VariableValue & _solid_salt;
  const unsigned int _solid_salt_varnum;
};
