//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ADImpresKinKineticPrecipitateMassTimeDerivative.h"

registerADMooseObject("ImpresKinApp", ADImpresKinKineticPrecipitateMassTimeDerivative);

InputParameters
ADImpresKinKineticPrecipitateMassTimeDerivative::validParams()
{
  InputParameters params = ADTimeKernel::validParams();
  params.set<bool>("use_displaced_mesh") = false;
  params.suppressParameter<bool>("use_displaced_mesh");
  params.addClassDescription(
      "AD nodally lumped time derivative of kinetic solid-halite mass per bulk volume");
  return params;
}

ADImpresKinKineticPrecipitateMassTimeDerivative::ADImpresKinKineticPrecipitateMassTimeDerivative(
    const InputParameters & parameters)
  : ADTimeKernel(parameters), _u_dot_nodal(_var.adDofValuesDot())
{
}

ADReal
ADImpresKinKineticPrecipitateMassTimeDerivative::computeQpResidual()
{
  return _test[_i][_qp] * _u_dot_nodal[_i];
}
