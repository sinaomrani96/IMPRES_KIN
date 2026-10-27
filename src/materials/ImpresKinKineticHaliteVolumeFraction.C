//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ImpresKinKineticHaliteVolumeFraction.h"

#include <algorithm>

registerMooseObject("ImpresKinApp", ImpresKinKineticHaliteVolumeFraction);

InputParameters
ImpresKinKineticHaliteVolumeFraction::validParams()
{
  InputParameters params = PorousFlowMaterialVectorBase::validParams();
  params.addRequiredCoupledVar("solid_salt",
                               "Immobile solid halite mass per unit bulk porous-medium volume");
  params.addRangeCheckedParam<Real>(
      "halite_density",
      2165.0,
      "halite_density > 0",
      "Density of solid halite used to convert solid mass to bulk volume fraction (kg/m^3)");
  // Use the established halite dependency category so PorousFlow automatically supplies this
  // material at nodes and/or quadrature points wherever its consumers require it.
  params.addPrivateParam<std::string>("pf_material_type", "halite");
  params.addClassDescription(
      "Converts immobile solid halite mass per bulk volume into a bulk halite volume fraction");
  return params;
}

ImpresKinKineticHaliteVolumeFraction::ImpresKinKineticHaliteVolumeFraction(
    const InputParameters & parameters)
  : PorousFlowMaterialVectorBase(parameters),
    _halite_density(getParam<Real>("halite_density")),
    _is_solid_salt_nodal(getFieldVar("solid_salt", 0)->isNodal()),
    _solid_salt(_nodal_material && _is_solid_salt_nodal ? coupledDofValues("solid_salt")
                                                        : coupledValue("solid_salt")),
    _halite_volume_fraction(
        declareProperty<Real>(_nodal_material ? "PorousFlow_kinetic_halite_volume_fraction_nodal"
                                              : "PorousFlow_kinetic_halite_volume_fraction_qp"))
{
}

void
ImpresKinKineticHaliteVolumeFraction::initQpStatefulProperties()
{
  computeQpProperties();
}

void
ImpresKinKineticHaliteVolumeFraction::computeQpProperties()
{
  _halite_volume_fraction[_qp] = std::max(_solid_salt[_qp], 0.0) / _halite_density;
}
