//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "ADKernel.h"
#include "PorousFlowDictator.h"

class BrineFluidProperties;

/**
 * AD Fischer-Burmeister complementarity equation for instantaneous halite equilibrium.
 */
class ADImpresKinLagrangeSaltEquilibrium : public ADKernel
{
public:
  static InputParameters validParams();
  ADImpresKinLagrangeSaltEquilibrium(const InputParameters & parameters);

protected:
  ADReal computeQpResidual() override;
  ADReal solubility() const;

  const PorousFlowDictator & _dictator;
  const Real _constant_solubility;
  const bool _use_eos_solubility;
  const BrineFluidProperties * const _brine_fp;
  const Real _t_c2k;
  const ADMaterialProperty<Real> & _temperature;
  const ADVariableValue & _xnacl;
  const unsigned int _xnacl_varnum;
  const ADVariableValue & _solid_salt;
  const unsigned int _solid_salt_varnum;
  const Real _solid_scale;
  const Real _mass_fraction_scale;
  const Real _smoothing;
};
