//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ImpresKinPorosityCurrentKineticHalite.h"

registerMooseObject("ImpresKinApp", ImpresKinPorosityCurrentKineticHalite);

InputParameters
ImpresKinPorosityCurrentKineticHalite::validParams()
{
  InputParameters params = ImpresKinPorosityCurrentMineral::validParams();
  params.addRequiredCoupledVar("solid_salt",
                               "Immobile solid halite mass per unit bulk porous-medium volume");
  params.addRangeCheckedParam<Real>(
      "halite_density",
      2165.0,
      "halite_density > 0",
      "Density used by the matching ImpresKinKineticHaliteVolumeFraction material (kg/m^3)");
  params.addClassDescription(
      "Current-mineral porosity with a fully assembled derivative with respect to kinetic solid "
      "halite");
  return params;
}

ImpresKinPorosityCurrentKineticHalite::ImpresKinPorosityCurrentKineticHalite(
    const InputParameters & parameters)
  : ImpresKinPorosityCurrentMineral(parameters),
    _halite_density(getParam<Real>("halite_density")),
    _is_solid_salt_nodal(getFieldVar("solid_salt", 0)->isNodal()),
    _solid_salt(_nodal_material && _is_solid_salt_nodal ? coupledDofValues("solid_salt")
                                                        : coupledValue("solid_salt")),
    _solid_salt_pvar(_dictator.isPorousFlowVariable(coupled("solid_salt"))
                         ? _dictator.porousFlowVariableNum(coupled("solid_salt"))
                         : 0)
{
  if (!_dictator.isPorousFlowVariable(coupled("solid_salt")))
    paramError("solid_salt", "solid_salt must be listed as a PorousFlow variable");
}

Real
ImpresKinPorosityCurrentKineticHalite::datNegInfinityQp(unsigned int pvar) const
{
  return ImpresKinPorosityCurrentMineral::datNegInfinityQp(pvar) -
         _equilibrium_weight * dCurrentHaliteDVar(pvar);
}

Real
ImpresKinPorosityCurrentKineticHalite::datZeroQp(unsigned int pvar) const
{
  return ImpresKinPorosityCurrentMineral::datZeroQp(pvar) -
         _equilibrium_weight * dCurrentHaliteDVar(pvar);
}

Real
ImpresKinPorosityCurrentKineticHalite::dCurrentHaliteDVar(unsigned int pvar) const
{
  // At the nonnegative bound, use the right derivative seen by admissible perturbations.
  if (pvar != _solid_salt_pvar || _solid_salt[_qp] < 0.0)
    return 0.0;

  return 1.0 / _halite_density;
}
