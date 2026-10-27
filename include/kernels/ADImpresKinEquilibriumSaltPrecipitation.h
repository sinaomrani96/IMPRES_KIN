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

/** AD conservative one-timestep equilibrium transfer between dissolved and solid salt. */
class ADImpresKinEquilibriumSaltPrecipitation : public ADTimeKernel
{
public:
  static InputParameters validParams();
  ADImpresKinEquilibriumSaltPrecipitation(const InputParameters & parameters);

protected:
  ADReal computeQpResidual() override;
  Real oldXnacl() const;
  Real oldSolidSalt() const;
  ADReal solubility() const;
  Real oldDissolvedSaltMass() const;
  ADReal requestedMassTransfer() const;
  ADReal transfer() const;

  const PorousFlowDictator & _dictator;
  const unsigned int _liquid_phase;
  const Real _constant_solubility;
  const bool _use_eos_solubility;
  const BrineFluidProperties * const _brine_fp;
  const Real _source_sign;
  const Real _t_c2k;
  const ADMaterialProperty<Real> & _porosity;
  const MaterialProperty<Real> & _porosity_old;
  const ADMaterialProperty<std::vector<Real>> & _saturation;
  const MaterialProperty<std::vector<Real>> & _saturation_old;
  const ADMaterialProperty<std::vector<Real>> & _density;
  const MaterialProperty<std::vector<Real>> & _density_old;
  const ADMaterialProperty<Real> & _temperature;
  const bool _is_xnacl_nodal;
  const VariableValue & _xnacl_old;
  const unsigned int _xnacl_varnum;
  const bool _is_solid_salt_nodal;
  const VariableValue & _solid_salt_old;
  const unsigned int _solid_salt_varnum;
};
