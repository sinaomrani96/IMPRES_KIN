//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ADImpresKinKineticHaliteVolumeFraction.h"

registerMooseObject("ImpresKinApp", ADImpresKinKineticHaliteVolumeFraction);

InputParameters
ADImpresKinKineticHaliteVolumeFraction::validParams()
{
  InputParameters params = PorousFlowMaterialVectorBase::validParams();
  params.addRequiredCoupledVar("solid_salt",
                               "Immobile solid halite mass per unit bulk porous-medium volume");
  params.addRangeCheckedParam<Real>(
      "halite_density",
      2165.0,
      "halite_density > 0",
      "Density of solid halite used to convert solid mass to bulk volume fraction (kg/m^3)");
  params.addPrivateParam<std::string>("pf_material_type", "halite");
  params.addClassDescription(
      "AD conversion of kinetic solid-halite mass per bulk volume to bulk halite volume fraction");
  return params;
}

ADImpresKinKineticHaliteVolumeFraction::ADImpresKinKineticHaliteVolumeFraction(
    const InputParameters & parameters)
  : PorousFlowMaterialVectorBase(parameters),
    _halite_density(getParam<Real>("halite_density")),
    _is_solid_salt_nodal(getFieldVar("solid_salt", 0)->isNodal()),
    _solid_salt(_nodal_material && _is_solid_salt_nodal ? coupledGenericDofValue<true>("solid_salt")
                                                        : coupledGenericValue<true>("solid_salt")),
    _halite_volume_fraction(
        declareADProperty<Real>(_nodal_material ? "PorousFlow_kinetic_halite_volume_fraction_nodal"
                                                : "PorousFlow_kinetic_halite_volume_fraction_qp"))
{
}

void
ADImpresKinKineticHaliteVolumeFraction::initQpStatefulProperties()
{
  computeQpProperties();
}

void
ADImpresKinKineticHaliteVolumeFraction::computeQpProperties()
{
  const ADReal solid =
      MetaPhysicL::raw_value(_solid_salt[_qp]) >= 0.0 ? _solid_salt[_qp] : ADReal(0.0);
  _halite_volume_fraction[_qp] = solid / _halite_density;
}
