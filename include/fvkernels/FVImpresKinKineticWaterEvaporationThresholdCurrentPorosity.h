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

class ImpresKinBrineCO2;

/** FV/AD kinetic water evaporation with gas-saturation threshold and current porosity. */
class FVImpresKinKineticWaterEvaporationThresholdCurrentPorosity : public FVElementalKernel
{
public:
  static InputParameters validParams();
  FVImpresKinKineticWaterEvaporationThresholdCurrentPorosity(const InputParameters & parameters);

protected:
  ADReal computeQpResidual() override;
  ADReal equilibriumGasWaterMassFraction() const;
  ADReal positivePart(const ADReal & value) const;

  const PorousFlowDictator & _dictator;
  const unsigned int _liquid_phase;
  const unsigned int _gas_phase;
  const unsigned int _water_component;
  const Real _rate_coefficient;
  const Real _constant_gas_water_mass_fraction;
  const Real _minimum_gas_saturation;
  const bool _use_eos_limit;
  const ImpresKinBrineCO2 * const _fluid_state;
  const Real _source_sign;
  const Real _t_c2k;
  const ADMaterialProperty<Real> & _porosity;
  const ADMaterialProperty<std::vector<Real>> & _saturation;
  const ADMaterialProperty<std::vector<Real>> & _density;
  const ADMaterialProperty<std::vector<Real>> & _porepressure;
  const ADMaterialProperty<Real> & _temperature;
  const ADMaterialProperty<std::vector<std::vector<Real>>> & _mass_frac;
  const Moose::Functor<ADReal> & _xnacl;
};
