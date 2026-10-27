//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "PorousFlowMaterialVectorBase.h"

/**
 * Mass-fraction material for a non-equilibrium CO2/brine evaporation formulation.
 *
 * The generic PorousFlowMassFraction material always computes the last component in every phase as
 * the complement.  In evaporation problems it is often useful to close the liquid and gas phases
 * differently: liquid water follows salinity, while gas CO2 follows gas water.
 */
class ImpresKinEvaporationMassFraction : public PorousFlowMaterialVectorBase
{
public:
  static InputParameters validParams();

  ImpresKinEvaporationMassFraction(const InputParameters & parameters);

protected:
  virtual void initQpStatefulProperties() override;
  virtual void computeQpProperties() override;

  void sizeProperties();
  void setMassFraction(unsigned int phase,
                       unsigned int component,
                       Real value,
                       const RealGradient & gradient = RealGradient());
  void addDerivative(unsigned int phase, unsigned int component, unsigned int var, Real value);

  MaterialProperty<std::vector<std::vector<Real>>> & _mass_frac;
  MaterialProperty<std::vector<std::vector<RealGradient>>> * const _grad_mass_frac;
  MaterialProperty<std::vector<std::vector<std::vector<Real>>>> & _dmass_frac_dvar;

  const unsigned int _liquid_phase;
  const unsigned int _gas_phase;
  const unsigned int _salt_component;
  const unsigned int _liquid_water_component;
  const unsigned int _gas_water_component;
  const unsigned int _liquid_co2_component;
  const unsigned int _gas_co2_component;

  const bool _is_xnacl_nodal;
  const bool _is_yh2o_nodal;
  const bool _is_liquid_co2_nodal;

  const VariableValue & _xnacl;
  const VariableGradient & _grad_xnacl;
  const VariableValue & _yh2o;
  const VariableGradient & _grad_yh2o;
  const VariableValue & _liquid_co2;
  const VariableGradient & _grad_liquid_co2;

  const unsigned int _xnacl_var_num;
  const unsigned int _yh2o_var_num;
  const unsigned int _liquid_co2_var_num;
};
