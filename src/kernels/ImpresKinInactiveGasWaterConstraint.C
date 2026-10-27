//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, see LICENSE for details

#include "ImpresKinInactiveGasWaterConstraint.h"

registerMooseObject("ImpresKinApp", ImpresKinInactiveGasWaterConstraint);

InputParameters
ImpresKinInactiveGasWaterConstraint::validParams()
{
  InputParameters params = ImpresKinEquilibriumWaterEvaporation::validParams();
  params.addClassDescription(
      "Preserves old gas-water mass fraction below a strict gas-saturation threshold and "
      "contributes nothing above that threshold");
  return params;
}

ImpresKinInactiveGasWaterConstraint::ImpresKinInactiveGasWaterConstraint(
    const InputParameters & parameters)
  : ImpresKinEquilibriumWaterEvaporation(parameters),
    _mass_frac_old_inactive(
        getMaterialPropertyOld<std::vector<std::vector<Real>>>("PorousFlow_mass_frac_nodal"))
{
  if (_dictator.notPorousFlowVariable(_var.number()))
    paramError("variable", "The gas-water variable must be a PorousFlow variable");
}

Real
ImpresKinInactiveGasWaterConstraint::computeQpResidual()
{
  if (gasActive())
    return 0.0;

  return _test[_i][_qp] * (_mass_frac[_i][_gas_phase][_water_component] -
                           _mass_frac_old_inactive[_i][_gas_phase][_water_component]);
}

Real
ImpresKinInactiveGasWaterConstraint::computeQpJacobian()
{
  if (gasActive())
    return 0.0;

  return ImpresKinEquilibriumWaterEvaporation::computeQpJacobian();
}

Real
ImpresKinInactiveGasWaterConstraint::computeQpOffDiagJacobian(unsigned int jvar)
{
  if (gasActive())
    return 0.0;

  return ImpresKinEquilibriumWaterEvaporation::computeQpOffDiagJacobian(jvar);
}
