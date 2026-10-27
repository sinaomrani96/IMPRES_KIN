//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, see LICENSE for details

#pragma once

#include "TimeDerivative.h"
#include "PorousFlowDictator.h"

class ImpresKinBrineCO2;

/**
 * Conservative liquid-storage-based transfer of water from liquid to gas.
 *
 * When gas saturation exceeds its strict threshold, the transfer is the current liquid water
 * storage multiplied by the positive difference between the equilibrium and old gas-water mass
 * fractions, divided by the timestep. Applying identical instances with opposite source_sign
 * values transfers equal mass into gas water and out of liquid water. No kinetic rate coefficient
 * is used.
 */
class ImpresKinConservativeEquilibriumWaterEvaporation : public TimeKernel
{
public:
  static InputParameters validParams();

  ImpresKinConservativeEquilibriumWaterEvaporation(const InputParameters & parameters);

protected:
  virtual Real computeQpResidual() override;
  virtual Real computeQpJacobian() override;
  virtual Real computeQpOffDiagJacobian(unsigned int jvar) override;

  bool gasActive() const;
  Real xnacl() const;
  Real equilibriumGasWaterMassFraction() const;
  void equilibriumData(unsigned int pvar, Real & value, Real & derivative) const;
  Real transfer() const;
  Real dTransfer(unsigned int pvar) const;
  Real computeQpJac(unsigned int pvar) const;

  const PorousFlowDictator & _dictator;
  const unsigned int _liquid_phase;
  const unsigned int _gas_phase;
  const unsigned int _water_component;
  const Real _constant_gas_water_mass_fraction;
  const Real _minimum_gas_saturation;
  const bool _use_eos_limit;
  const ImpresKinBrineCO2 * const _fluid_state;
  const Real _source_sign;
  const Real _t_c2k;

  const MaterialProperty<Real> & _porosity;
  const MaterialProperty<std::vector<Real>> & _dporosity_dvar;
  const MaterialProperty<std::vector<Real>> & _saturation;
  const MaterialProperty<std::vector<std::vector<Real>>> & _dsaturation_dvar;
  const MaterialProperty<std::vector<Real>> & _density;
  const MaterialProperty<std::vector<std::vector<Real>>> & _ddensity_dvar;
  const MaterialProperty<std::vector<Real>> & _porepressure;
  const MaterialProperty<std::vector<std::vector<Real>>> & _dporepressure_dvar;
  const MaterialProperty<Real> & _temperature;
  const MaterialProperty<std::vector<Real>> & _dtemperature_dvar;
  const MaterialProperty<std::vector<std::vector<Real>>> & _mass_frac_old;

  const bool _is_xnacl_nodal;
  const VariableValue & _xnacl;
  const bool _xnacl_is_porflow_var;
  const unsigned int _xvar;
};
