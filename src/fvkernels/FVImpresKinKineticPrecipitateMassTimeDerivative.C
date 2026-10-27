//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "FVImpresKinKineticPrecipitateMassTimeDerivative.h"

registerADMooseObject("ImpresKinApp", FVImpresKinKineticPrecipitateMassTimeDerivative);

InputParameters
FVImpresKinKineticPrecipitateMassTimeDerivative::validParams()
{
  InputParameters params = FVTimeKernel::validParams();
  params.addClassDescription(
      "FV/AD conservative time derivative of solid-halite mass per unit bulk volume");
  return params;
}

FVImpresKinKineticPrecipitateMassTimeDerivative::FVImpresKinKineticPrecipitateMassTimeDerivative(
    const InputParameters & parameters)
  : FVTimeKernel(parameters)
{
}
