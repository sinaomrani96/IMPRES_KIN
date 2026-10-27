//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html

#include "ImpresKinKineticPrecipitateMassTimeDerivative.h"

registerMooseObject("ImpresKinApp", ImpresKinKineticPrecipitateMassTimeDerivative);

InputParameters
ImpresKinKineticPrecipitateMassTimeDerivative::validParams()
{
  InputParameters params = MassLumpedTimeDerivative::validParams();
  params.set<bool>("use_displaced_mesh") = false;
  params.suppressParameter<bool>("use_displaced_mesh");
  params.addClassDescription(
      "Nodally lumped time derivative of explicit kinetic solid-halite mass per bulk volume");
  return params;
}

ImpresKinKineticPrecipitateMassTimeDerivative::ImpresKinKineticPrecipitateMassTimeDerivative(
    const InputParameters & parameters)
  : MassLumpedTimeDerivative(parameters)
{
}
