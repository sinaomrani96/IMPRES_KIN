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

class ImpresKinBrineCO2;

/**
 * Algebraic equilibrium constraint for gas-phase water mass fraction.
 *
 * Below or at minimum_gas_saturation, the gas water mass fraction is constrained to zero. Above
 * the threshold, it is constrained to its equilibrium value. This object replaces a kinetic
 * evaporation source and does not use a rate coefficient.
 */
class ImpresKinEquilibriumWaterEvaporation : public Kernel
{
public:
  static InputParameters validParams();

  ImpresKinEquilibriumWaterEvaporation(const InputParameters & parameters);

protected:
  virtual Real computeQpResidual() override;
  virtual Real computeQpJacobian() override;
  virtual Real computeQpOffDiagJacobian(unsigned int jvar) override;

  bool gasActive() const;
  Real xnacl() const;
  Real equilibriumGasWaterMassFraction() const;
  void equilibriumData(unsigned int pvar, Real & value, Real & derivative) const;
  Real computeQpJac(unsigned int pvar) const;

  const PorousFlowDictator & _dictator;
  const unsigned int _gas_phase;
  const unsigned int _water_component;
  const Real _constant_gas_water_mass_fraction;
  const Real _minimum_gas_saturation;
  const bool _use_eos_limit;
  const ImpresKinBrineCO2 * const _fluid_state;
  const Real _t_c2k;

  const MaterialProperty<std::vector<Real>> & _saturation;
  const MaterialProperty<std::vector<Real>> & _porepressure;
  const MaterialProperty<std::vector<std::vector<Real>>> & _dporepressure_dvar;
  const MaterialProperty<Real> & _temperature;
  const MaterialProperty<std::vector<Real>> & _dtemperature_dvar;
  const MaterialProperty<std::vector<std::vector<Real>>> & _mass_frac;
  const MaterialProperty<std::vector<std::vector<std::vector<Real>>>> & _dmass_frac_dvar;

  const bool _is_xnacl_nodal;
  const VariableValue & _xnacl;
  const bool _xnacl_is_porflow_var;
  const unsigned int _xvar;
};
