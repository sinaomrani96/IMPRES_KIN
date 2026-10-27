//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "PorousFlowMaterialVectorBase.h"

/** AD mass-fraction closure for the non-equilibrium CO2/brine evaporation formulation. */
class ADImpresKinEvaporationMassFraction : public PorousFlowMaterialVectorBase
{
public:
  static InputParameters validParams();
  ADImpresKinEvaporationMassFraction(const InputParameters & parameters);

protected:
  void initQpStatefulProperties() override;
  void computeQpProperties() override;
  void sizeProperties();
  void setMassFraction(unsigned int phase,
                       unsigned int component,
                       const ADReal & value,
                       const ADRealGradient & gradient = ADRealGradient());

  ADMaterialProperty<std::vector<std::vector<Real>>> & _mass_frac;
  ADMaterialProperty<std::vector<std::vector<RealGradient>>> * const _grad_mass_frac;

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
  const ADVariableValue & _xnacl;
  const ADVariableGradient & _grad_xnacl;
  const ADVariableValue & _yh2o;
  const ADVariableGradient & _grad_yh2o;
  const ADVariableValue & _liquid_co2;
  const ADVariableGradient & _grad_liquid_co2;
};
