//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html

#include "ImpresKinPermeabilityKozenyCarmanPorosityZero.h"

registerMooseObject("ImpresKinApp", ImpresKinPermeabilityKozenyCarmanPorosityZero);
registerMooseObject("ImpresKinApp", ADImpresKinPermeabilityKozenyCarmanPorosityZero);

template <bool is_ad>
InputParameters
ImpresKinPermeabilityKozenyCarmanPorosityZeroTempl<is_ad>::validParams()
{
  InputParameters params = PorousFlowPermeabilityKozenyCarmanBase::validParams();
  params.set<Real>("n") = 0.0;
  params.suppressParameter<Real>("n");
  params.addRequiredCoupledVar(
      "porosity_zero",
      "Reference porosity phi0 in the permeability relationship. This should be a real number or a "
      "constant monomial variable.");
  params.addRequiredRangeCheckedParam<Real>("A", "A > 0", "Permeability multiplying factor");
  params.addClassDescription("Calculates permeability using k = k_ijk * A * (1 + phi - phi0)^m.");
  return params;
}

template <bool is_ad>
ImpresKinPermeabilityKozenyCarmanPorosityZeroTempl<
    is_ad>::ImpresKinPermeabilityKozenyCarmanPorosityZeroTempl(const InputParameters & parameters)
  : PorousFlowPermeabilityKozenyCarmanBaseTempl<is_ad>(parameters),
    _porosity_zero(this->coupledValue("porosity_zero")),
    _A(this->template getParam<Real>("A"))
{
}

template <bool is_ad>
Real
ImpresKinPermeabilityKozenyCarmanPorosityZeroTempl<is_ad>::computeA() const
{
  return _A;
}

template <bool is_ad>
void
ImpresKinPermeabilityKozenyCarmanPorosityZeroTempl<is_ad>::computeQpProperties()
{
  using std::pow;

  const Real A = computeA();
  const auto porosity_factor = 1.0 + this->_porosity_qp[_qp] - _porosity_zero[_qp];
  this->_permeability_qp[_qp] = this->_k_anisotropy * A * pow(porosity_factor, this->_m);

  if constexpr (!is_ad)
  {
    (*this->_dpermeability_qp_dvar)[_qp].resize(_num_var, RealTensorValue());
    for (const auto v : make_range(_num_var))
      (*this->_dpermeability_qp_dvar)[_qp][v] = (*this->_dporosity_qp_dvar)[_qp][v] *
                                                this->_k_anisotropy * A * this->_m *
                                                pow(porosity_factor, this->_m - 1.0);

    (*this->_dpermeability_qp_dgradvar)[_qp].resize(LIBMESH_DIM);
    for (const auto i : make_range(Moose::dim))
    {
      (*this->_dpermeability_qp_dgradvar)[_qp][i].resize(_num_var, RealTensorValue());
      for (const auto v : make_range(_num_var))
        (*this->_dpermeability_qp_dgradvar)[_qp][i][v] =
            (*this->_dporosity_qp_dgradvar)[_qp][v](i) * this->_k_anisotropy * A * this->_m *
            pow(porosity_factor, this->_m - 1.0);
    }
  }
}

template class ImpresKinPermeabilityKozenyCarmanPorosityZeroTempl<false>;
template class ImpresKinPermeabilityKozenyCarmanPorosityZeroTempl<true>;
