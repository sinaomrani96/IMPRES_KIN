//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ADImpresKinPorosityCurrentMineral.h"

#include <limits>

registerMooseObject("ImpresKinApp", ADImpresKinPorosityCurrentMineral);

InputParameters
ADImpresKinPorosityCurrentMineral::validParams()
{
  InputParameters params = ADPorousFlowPorosityBase::validParams();
  params.addRequiredCoupledVar(
      "porosity_zero",
      "Mineral-free porosity; this must be a real number or a constant monomial variable");
  params.addParam<bool>(
      "chemical_equilibrium", true, "Whether the current equilibrium mineral reduces porosity");
  params.addParam<std::string>(
      "equilibrium_mineral",
      "halite_volume_fraction",
      "Stem of the AD equilibrium-mineral volume-fraction material property");
  params.addParam<Real>("equilibrium_reference",
                        0.0,
                        "Mineral volume fraction at which porosity equals porosity_zero");
  params.addParam<Real>(
      "equilibrium_weight", 1.0, "Weight multiplying the equilibrium-mineral volume fraction");
  params.addParam<Real>("porosity_min",
                        std::numeric_limits<Real>::lowest(),
                        "Minimum allowed porosity; by default no floor is imposed");
  params.addRangeCheckedParam<Real>(
      "zero_modifier",
      1.0e-3,
      "zero_modifier >= 0 & zero_modifier <= 1",
      "Multiplier retained on the AD derivative while porosity is at its lower floor");
  params.addClassDescription(
      "AD porosity reduced by the current equilibrium-mineral volume fraction");
  return params;
}

ADImpresKinPorosityCurrentMineral::ADImpresKinPorosityCurrentMineral(
    const InputParameters & parameters)
  : ADPorousFlowPorosityBase(parameters),
    _porosity_zero(coupledValue("porosity_zero")),
    _chemical_equilibrium(getParam<bool>("chemical_equilibrium")),
    _equilibrium_weight(getParam<Real>("equilibrium_weight")),
    _equilibrium_reference(getParam<Real>("equilibrium_reference")),
    _equilibrium_mineral(_chemical_equilibrium
                             ? &getADMaterialProperty<Real>(
                                   "PorousFlow_" + getParam<std::string>("equilibrium_mineral") +
                                   (_nodal_material ? "_nodal" : "_qp"))
                             : nullptr),
    _porosity_min(getParam<Real>("porosity_min")),
    _zero_modifier(getParam<Real>("zero_modifier"))
{
}

ADReal
ADImpresKinPorosityCurrentMineral::currentPorosity() const
{
  ADReal result = _porosity_zero[0];
  if (_chemical_equilibrium)
    result -= _equilibrium_weight * ((*_equilibrium_mineral)[_qp] - _equilibrium_reference);
  return result;
}

void
ADImpresKinPorosityCurrentMineral::initQpStatefulProperties()
{
  const ADReal unfloored = currentPorosity();
  _porosity[_qp] =
      MetaPhysicL::raw_value(unfloored) < _porosity_min ? ADReal(_porosity_min) : unfloored;
}

void
ADImpresKinPorosityCurrentMineral::computeQpProperties()
{
  const ADReal unfloored = currentPorosity();
  if (MetaPhysicL::raw_value(unfloored) < _porosity_min)
    _porosity[_qp] =
        _porosity_min + _zero_modifier * (unfloored - MetaPhysicL::raw_value(unfloored));
  else
    _porosity[_qp] = unfloored;
}
