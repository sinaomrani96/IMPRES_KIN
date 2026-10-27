//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ImpresKinPorosityCurrentMineral.h"

registerMooseObject("ImpresKinApp", ImpresKinPorosityCurrentMineral);

InputParameters
ImpresKinPorosityCurrentMineral::validParams()
{
  InputParameters params = PorousFlowPorosity::validParams();
  params.set<bool>("chemical_equilibrium") = true;
  params.addClassDescription(
      "PorousFlow porosity using the current, rather than old, equilibrium-mineral volume "
      "fraction");
  return params;
}

ImpresKinPorosityCurrentMineral::ImpresKinPorosityCurrentMineral(const InputParameters & parameters)
  : PorousFlowPorosity(parameters),
    _equilibrium_mineral(
        _chemical_equilibrium
            ? (_nodal_material
                   ? &getMaterialProperty<Real>(
                         "PorousFlow_" + getParam<std::string>("equilibrium_mineral") + "_nodal")
                   : &getMaterialProperty<Real>(
                         "PorousFlow_" + getParam<std::string>("equilibrium_mineral") + "_qp"))
            : nullptr)
{
}

Real
ImpresKinPorosityCurrentMineral::atNegInfinityQp() const
{
  Real result = PorousFlowPorosity::atNegInfinityQp();
  if (_chemical_equilibrium)
    result +=
        _equilibrium_weight * ((*_equilibrium_mineral_old)[_qp] - (*_equilibrium_mineral)[_qp]);
  return result;
}

Real
ImpresKinPorosityCurrentMineral::atZeroQp() const
{
  Real result = PorousFlowPorosity::atZeroQp();
  if (_chemical_equilibrium)
    result +=
        _equilibrium_weight * ((*_equilibrium_mineral_old)[_qp] - (*_equilibrium_mineral)[_qp]);
  return result;
}
