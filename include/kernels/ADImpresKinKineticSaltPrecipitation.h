//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "ADTimeKernel.h"
#include "PorousFlowDictator.h"

class BrineFluidProperties;

/** AD version of reversible kinetic halite precipitation and dissolution. */
class ADImpresKinKineticSaltPrecipitation : public ADTimeKernel
{
public:
  static InputParameters validParams();
  ADImpresKinKineticSaltPrecipitation(const InputParameters & parameters);

protected:
  ADReal computeQpResidual() override;
  ADReal xnacl() const;
  ADReal solidSalt() const;
  ADReal solubility() const;
  ADReal positivePart(const ADReal & value) const;
  virtual ADReal porosity() const;
  virtual ADReal precipitationRate() const;
  virtual ADReal dissolutionRate() const;
  ADReal netTransfer() const;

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
  const ADMaterialProperty<std::vector<Real>> & _saturation;
  const ADMaterialProperty<std::vector<Real>> & _density;
  const ADMaterialProperty<Real> & _temperature;
  const bool _is_xnacl_nodal;
  const ADVariableValue & _xnacl;
  const unsigned int _xnacl_varnum;
  const bool _is_solid_salt_nodal;
  const ADVariableValue & _solid_salt;
  const unsigned int _solid_salt_varnum;
};

/** AD kinetic transfer using current rather than old porosity. */
class ADImpresKinKineticSaltPrecipitationCurrentPorosity
  : public ADImpresKinKineticSaltPrecipitation
{
public:
  static InputParameters validParams();
  ADImpresKinKineticSaltPrecipitationCurrentPorosity(const InputParameters & parameters);

protected:
  ADReal porosity() const override;
  const ADMaterialProperty<Real> & _current_porosity;
};

/** AD current-porosity kinetic transfer with C1 activation switches. */
class ADImpresKinKineticSaltPrecipitationSmoothCurrentPorosity
  : public ADImpresKinKineticSaltPrecipitationCurrentPorosity
{
public:
  static InputParameters validParams();
  ADImpresKinKineticSaltPrecipitationSmoothCurrentPorosity(const InputParameters & parameters);

protected:
  ADReal smoothPositive(const ADReal & value, Real width) const;
  ADReal precipitationRate() const override;
  ADReal dissolutionRate() const override;
  const Real _mass_fraction_smoothing_width;
  const Real _solid_salt_smoothing_width;
};

/** Smoothed AD transfer requiring both dissolved and solid salt to be PorousFlow variables. */
class ADImpresKinKineticSaltPrecipitationSmoothCoupledPorosity
  : public ADImpresKinKineticSaltPrecipitationSmoothCurrentPorosity
{
public:
  static InputParameters validParams();
  ADImpresKinKineticSaltPrecipitationSmoothCoupledPorosity(const InputParameters & parameters);
};
