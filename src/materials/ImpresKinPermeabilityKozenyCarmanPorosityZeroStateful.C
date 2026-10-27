//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ImpresKinPermeabilityKozenyCarmanPorosityZeroStateful.h"

#include <cmath>

registerMooseObject("ImpresKinApp", ImpresKinPermeabilityKozenyCarmanPorosityZeroStateful);
registerMooseObject("ImpresKinApp", ADImpresKinPermeabilityKozenyCarmanPorosityZeroStateful);

template <bool is_ad>
InputParameters
ImpresKinPermeabilityKozenyCarmanPorosityZeroStatefulTempl<is_ad>::validParams()
{
  InputParameters params = ImpresKinPermeabilityKozenyCarmanPorosityZeroTempl<is_ad>::validParams();
  params.addClassDescription(
      "Calculates Kozeny-Carman permeability and initializes its stateful value for lagged "
      "material consumers");
  return params;
}

template <bool is_ad>
ImpresKinPermeabilityKozenyCarmanPorosityZeroStatefulTempl<is_ad>::
    ImpresKinPermeabilityKozenyCarmanPorosityZeroStatefulTempl(const InputParameters & parameters)
  : ImpresKinPermeabilityKozenyCarmanPorosityZeroTempl<is_ad>(parameters)
{
}

template <bool is_ad>
void
ImpresKinPermeabilityKozenyCarmanPorosityZeroStatefulTempl<is_ad>::initQpStatefulProperties()
{
  using std::pow;

  const auto porosity_factor =
      1.0 + this->_porosity_qp[this->_qp] - this->_porosity_zero[this->_qp];
  this->_permeability_qp[this->_qp] =
      this->_k_anisotropy * this->_A * pow(porosity_factor, this->_m);
}

template class ImpresKinPermeabilityKozenyCarmanPorosityZeroStatefulTempl<false>;
template class ImpresKinPermeabilityKozenyCarmanPorosityZeroStatefulTempl<true>;
