//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html

#pragma once

#include "PorousFlowPermeabilityKozenyCarmanBase.h"

/**
 * Computes permeability from the change in porosity relative to a coupled
 * reference porosity:
 *
 * k = k_ijk * A * (1 + phi - phi0)^m
 */
template <bool is_ad>
class ImpresKinPermeabilityKozenyCarmanPorosityZeroTempl
  : public PorousFlowPermeabilityKozenyCarmanBaseTempl<is_ad>
{
public:
  static InputParameters validParams();

  ImpresKinPermeabilityKozenyCarmanPorosityZeroTempl(const InputParameters & parameters);

protected:
  void computeQpProperties() override;

  /// Returns the constant permeability multiplying factor
  Real computeA() const override;

  /// Reference porosity
  const VariableValue & _porosity_zero;

  /// Permeability multiplying factor
  const Real _A;

  usingPorousFlowPermeabilityBaseMembers;
};

typedef ImpresKinPermeabilityKozenyCarmanPorosityZeroTempl<false>
    ImpresKinPermeabilityKozenyCarmanPorosityZero;
typedef ImpresKinPermeabilityKozenyCarmanPorosityZeroTempl<true>
    ADImpresKinPermeabilityKozenyCarmanPorosityZero;
