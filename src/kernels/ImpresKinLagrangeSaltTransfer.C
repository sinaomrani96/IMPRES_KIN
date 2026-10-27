//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, see LICENSE for details

#include "ImpresKinLagrangeSaltTransfer.h"

#include <cmath>

registerMooseObject("ImpresKinApp", ImpresKinLagrangeSaltTransfer);

InputParameters
ImpresKinLagrangeSaltTransfer::validParams()
{
  InputParameters params = Kernel::validParams();
  params.addRequiredCoupledVar("transfer_rate",
                               "Solved salt-transfer rate measured in kg/(m^3 bulk s)");
  params.addParam<Real>(
      "source_sign", 1.0, "Use -1 in the dissolved-salt equation and 1 in the solid equation");
  params.addClassDescription(
      "Applies one side of an equal-and-opposite dissolved/solid salt transfer");
  return params;
}

ImpresKinLagrangeSaltTransfer::ImpresKinLagrangeSaltTransfer(const InputParameters & parameters)
  : Kernel(parameters),
    _transfer_rate(coupledValue("transfer_rate")),
    _transfer_rate_var(coupled("transfer_rate")),
    _source_sign(getParam<Real>("source_sign"))
{
  if (std::abs(std::abs(_source_sign) - 1.0) > 1.0e-12)
    paramError("source_sign", "source_sign must be exactly -1 or 1");
}

Real
ImpresKinLagrangeSaltTransfer::computeQpResidual()
{
  return -_source_sign * _test[_i][_qp] * _transfer_rate[_qp];
}

Real
ImpresKinLagrangeSaltTransfer::computeQpJacobian()
{
  return 0.0;
}

Real
ImpresKinLagrangeSaltTransfer::computeQpOffDiagJacobian(unsigned int jvar)
{
  if (jvar != _transfer_rate_var)
    return 0.0;

  return -_source_sign * _test[_i][_qp] * _phi[_j][_qp];
}
