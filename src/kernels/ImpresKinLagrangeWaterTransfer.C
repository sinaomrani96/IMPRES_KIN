//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, see LICENSE for details

#include "ImpresKinLagrangeWaterTransfer.h"

registerMooseObject("ImpresKinApp", ImpresKinLagrangeWaterTransfer);

InputParameters
ImpresKinLagrangeWaterTransfer::validParams()
{
  InputParameters params = Kernel::validParams();
  params.addRequiredCoupledVar("transfer_rate",
                               "Solved water-transfer rate supplied by the equilibrium constraint");
  params.addParam<Real>(
      "source_sign", 1.0, "Use 1 in the gas-water equation and -1 in the liquid-water equation");
  params.addClassDescription(
      "Applies a solved Lagrange-multiplier water-transfer rate as a component source or sink");
  return params;
}

ImpresKinLagrangeWaterTransfer::ImpresKinLagrangeWaterTransfer(const InputParameters & parameters)
  : Kernel(parameters),
    _transfer_rate(coupledValue("transfer_rate")),
    _transfer_rate_var(coupled("transfer_rate")),
    _source_sign(getParam<Real>("source_sign"))
{
  if (_source_sign == 0.0)
    paramError("source_sign", "source_sign must be nonzero");
}

Real
ImpresKinLagrangeWaterTransfer::computeQpResidual()
{
  return -_source_sign * _test[_i][_qp] * _transfer_rate[_qp];
}

Real
ImpresKinLagrangeWaterTransfer::computeQpJacobian()
{
  return 0.0;
}

Real
ImpresKinLagrangeWaterTransfer::computeQpOffDiagJacobian(unsigned int jvar)
{
  if (jvar != _transfer_rate_var)
    return 0.0;

  return -_source_sign * _test[_i][_qp] * _phi[_j][_qp];
}
