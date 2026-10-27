//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ADImpresKinPorosityCurrentKineticHalite.h"

#include <limits>

registerMooseObject("ImpresKinApp", ADImpresKinPorosityCurrentKineticHalite);

InputParameters
ADImpresKinPorosityCurrentKineticHalite::validParams()
{
  InputParameters params = ADPorousFlowPorosityBase::validParams();
  params.addRequiredCoupledVar(
      "porosity_zero",
      "Mineral-free porosity; this must be a real number or a constant monomial variable");
  params.addRequiredCoupledVar("solid_salt",
                               "Immobile solid halite mass per unit bulk porous-medium volume");
  params.addParam<bool>(
      "chemical_equilibrium", true, "Whether current kinetic halite reduces the porosity");
  params.addParam<std::string>(
      "equilibrium_mineral",
      "kinetic_halite_volume_fraction",
      "Compatibility parameter naming the matching kinetic-halite volume-fraction property; the "
      "AD material obtains the same value directly from solid_salt to retain its derivative");
  params.addParam<Real>("equilibrium_reference",
                        0.0,
                        "Halite volume fraction at which porosity equals porosity_zero");
  params.addParam<Real>("equilibrium_weight", 1.0, "Weight multiplying halite volume fraction");
  params.addRangeCheckedParam<Real>(
      "halite_density", 2165.0, "halite_density > 0", "Density of solid halite (kg/m^3)");
  params.addParam<Real>("porosity_min",
                        std::numeric_limits<Real>::lowest(),
                        "Minimum allowed porosity; by default no floor is imposed");
  params.addRangeCheckedParam<Real>(
      "zero_modifier",
      1.0e-3,
      "zero_modifier >= 0 & zero_modifier <= 1",
      "Multiplier retained on the AD derivative while porosity is at its lower floor");
  params.addClassDescription(
      "AD porosity reduced by the current kinetic solid-halite volume fraction");
  return params;
}

ADImpresKinPorosityCurrentKineticHalite::ADImpresKinPorosityCurrentKineticHalite(
    const InputParameters & parameters)
  : ADPorousFlowPorosityBase(parameters),
    _porosity_zero(coupledValue("porosity_zero")),
    _chemical_equilibrium(getParam<bool>("chemical_equilibrium")),
    _equilibrium_weight(getParam<Real>("equilibrium_weight")),
    _equilibrium_reference(getParam<Real>("equilibrium_reference")),
    _halite_density(getParam<Real>("halite_density")),
    _is_solid_salt_nodal(getFieldVar("solid_salt", 0)->isNodal()),
    _solid_salt(_nodal_material && _is_solid_salt_nodal ? coupledGenericDofValue<true>("solid_salt")
                                                        : coupledGenericValue<true>("solid_salt")),
    _porosity_min(getParam<Real>("porosity_min")),
    _zero_modifier(getParam<Real>("zero_modifier"))
{
}

ADReal
ADImpresKinPorosityCurrentKineticHalite::currentPorosity() const
{
  ADReal result = _porosity_zero[0];
  if (_chemical_equilibrium)
  {
    const ADReal solid =
        MetaPhysicL::raw_value(_solid_salt[_qp]) >= 0.0 ? _solid_salt[_qp] : ADReal(0.0);
    result -= _equilibrium_weight * (solid / _halite_density - _equilibrium_reference);
  }
  return result;
}

void
ADImpresKinPorosityCurrentKineticHalite::initQpStatefulProperties()
{
  const ADReal unfloored = currentPorosity();
  _porosity[_qp] =
      MetaPhysicL::raw_value(unfloored) < _porosity_min ? ADReal(_porosity_min) : unfloored;
}

void
ADImpresKinPorosityCurrentKineticHalite::computeQpProperties()
{
  const ADReal unfloored = currentPorosity();
  if (MetaPhysicL::raw_value(unfloored) < _porosity_min)
    // Preserve the exact floor value while retaining the same weakened derivative used by the
    // non-AD PorousFlow porosity floor.
    _porosity[_qp] =
        _porosity_min + _zero_modifier * (unfloored - MetaPhysicL::raw_value(unfloored));
  else
    _porosity[_qp] = unfloored;
}
