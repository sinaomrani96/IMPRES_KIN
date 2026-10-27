//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "ImpresKinPermeabilityKozenyCarmanPorosityZero.h"

/**
 * Kozeny-Carman permeability with an initialized old value for lagged material consumers.
 */
template <bool is_ad>
class ImpresKinPermeabilityKozenyCarmanPorosityZeroStatefulTempl
  : public ImpresKinPermeabilityKozenyCarmanPorosityZeroTempl<is_ad>
{
public:
  static InputParameters validParams();

  ImpresKinPermeabilityKozenyCarmanPorosityZeroStatefulTempl(const InputParameters & parameters);

protected:
  virtual void initQpStatefulProperties() override;
};

typedef ImpresKinPermeabilityKozenyCarmanPorosityZeroStatefulTempl<false>
    ImpresKinPermeabilityKozenyCarmanPorosityZeroStateful;
typedef ImpresKinPermeabilityKozenyCarmanPorosityZeroStatefulTempl<true>
    ADImpresKinPermeabilityKozenyCarmanPorosityZeroStateful;
