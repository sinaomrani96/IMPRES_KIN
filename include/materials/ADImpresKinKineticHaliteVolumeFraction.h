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
 * AD conversion of kinetic solid-salt mass per bulk volume to halite volume fraction.
 */
class ADImpresKinKineticHaliteVolumeFraction : public PorousFlowMaterialVectorBase
{
public:
  static InputParameters validParams();
  ADImpresKinKineticHaliteVolumeFraction(const InputParameters & parameters);

protected:
  void initQpStatefulProperties() override;
  void computeQpProperties() override;

  const Real _halite_density;
  const bool _is_solid_salt_nodal;
  const ADVariableValue & _solid_salt;
  ADMaterialProperty<Real> & _halite_volume_fraction;
};
