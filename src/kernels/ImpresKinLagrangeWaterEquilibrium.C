//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, see LICENSE for details

#include "ImpresKinLagrangeWaterEquilibrium.h"

registerMooseObject("ImpresKinApp", ImpresKinLagrangeWaterEquilibrium);

InputParameters
ImpresKinLagrangeWaterEquilibrium::validParams()
{
  InputParameters params = ImpresKinEquilibriumWaterEvaporation::validParams();
  params.addClassDescription(
      "Uses a Lagrange multiplier to enforce gas-water equilibrium above a strict gas-saturation "
      "threshold and zero water transfer below it");
  return params;
}

ImpresKinLagrangeWaterEquilibrium::ImpresKinLagrangeWaterEquilibrium(
    const InputParameters & parameters)
  : ImpresKinEquilibriumWaterEvaporation(parameters)
{
  if (!_dictator.notPorousFlowVariable(_var.number()))
    paramError("variable", "The transfer-rate variable must not be a PorousFlow variable");
}

Real
ImpresKinLagrangeWaterEquilibrium::computeQpResidual()
{
  if (gasActive())
    return ImpresKinEquilibriumWaterEvaporation::computeQpResidual();

  return _test[_i][_qp] * _u[_qp];
}

Real
ImpresKinLagrangeWaterEquilibrium::computeQpJacobian()
{
  if (gasActive())
    return 0.0;

  return _test[_i][_qp] * _phi[_j][_qp];
}

Real
ImpresKinLagrangeWaterEquilibrium::computeQpOffDiagJacobian(unsigned int jvar)
{
  if (!gasActive())
    return 0.0;

  return ImpresKinEquilibriumWaterEvaporation::computeQpOffDiagJacobian(jvar);
}
