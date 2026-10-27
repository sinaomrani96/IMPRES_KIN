//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "FVElementalKernel.h"
#include "PorousFlowDictator.h"

class BrineFluidProperties;

/** FV/AD reversible kinetic halite precipitation and dissolution source. */
class FVImpresKinKineticSaltPrecipitation : public FVElementalKernel
{
public:
  static InputParameters validParams();
  FVImpresKinKineticSaltPrecipitation(const InputParameters & parameters);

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
  const Moose::Functor<ADReal> & _xnacl;
  const Moose::Functor<ADReal> & _solid_salt;
};

/** FV/AD kinetic transfer using current porosity. */
class FVImpresKinKineticSaltPrecipitationCurrentPorosity
  : public FVImpresKinKineticSaltPrecipitation
{
public:
  static InputParameters validParams();
  FVImpresKinKineticSaltPrecipitationCurrentPorosity(const InputParameters & parameters);

protected:
  ADReal porosity() const override;
  const ADMaterialProperty<Real> & _current_porosity;
};

/** FV/AD current-porosity transfer with C1 activation switches. */
class FVImpresKinKineticSaltPrecipitationSmoothCurrentPorosity
  : public FVImpresKinKineticSaltPrecipitationCurrentPorosity
{
public:
  static InputParameters validParams();
  FVImpresKinKineticSaltPrecipitationSmoothCurrentPorosity(const InputParameters & parameters);

protected:
  ADReal smoothPositive(const ADReal & value, Real width) const;
  ADReal precipitationRate() const override;
  ADReal dissolutionRate() const override;

  const Real _mass_fraction_smoothing_width;
  const Real _solid_salt_smoothing_width;
};

/**
 * FV alias of the fully coupled smooth formulation.  FV functors already retain all AD
 * dependencies, so its equations are identical to the smooth-current-porosity class.
 */
class FVImpresKinKineticSaltPrecipitationSmoothCoupledPorosity
  : public FVImpresKinKineticSaltPrecipitationSmoothCurrentPorosity
{
public:
  static InputParameters validParams();
  FVImpresKinKineticSaltPrecipitationSmoothCoupledPorosity(const InputParameters & parameters);
};
