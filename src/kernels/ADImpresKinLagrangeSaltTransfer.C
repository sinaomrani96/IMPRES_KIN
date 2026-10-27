//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ADImpresKinLagrangeSaltTransfer.h"

#include <cmath>

registerADMooseObject("ImpresKinApp", ADImpresKinLagrangeSaltTransfer);

InputParameters
ADImpresKinLagrangeSaltTransfer::validParams()
{
  InputParameters params = ADKernel::validParams();
  params.addRequiredCoupledVar("transfer_rate",
                               "Solved salt-transfer rate measured in kg/(m^3 bulk s)");
  params.addParam<Real>(
      "source_sign", 1.0, "Use -1 in the dissolved-salt equation and 1 in the solid equation");
  params.addClassDescription(
      "AD equal-and-opposite transfer term for dissolved and precipitated salt equations");
  return params;
}

ADImpresKinLagrangeSaltTransfer::ADImpresKinLagrangeSaltTransfer(const InputParameters & parameters)
  : ADKernel(parameters),
    _transfer_rate(adCoupledValue("transfer_rate")),
    _source_sign(getParam<Real>("source_sign"))
{
  if (std::abs(std::abs(_source_sign) - 1.0) > 1.0e-12)
    paramError("source_sign", "source_sign must be exactly -1 or 1");
}

ADReal
ADImpresKinLagrangeSaltTransfer::computeQpResidual()
{
  return -_source_sign * _test[_i][_qp] * _transfer_rate[_qp];
}
