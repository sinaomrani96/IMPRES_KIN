//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ADImpresKinPrecipitateMassTimeDerivative.h"

registerADMooseObject("ImpresKinApp", ADImpresKinPrecipitateMassTimeDerivative);

InputParameters
ADImpresKinPrecipitateMassTimeDerivative::validParams()
{
  InputParameters params = ADTimeKernel::validParams();
  params.addRangeCheckedParam<Real>(
      "halite_density",
      2165.0,
      "halite_density > 0",
      "Density of solid halite (kg/m^3), matching ADPorousFlowHaliteVolumeFraction");
  params.set<bool>("use_displaced_mesh") = false;
  params.suppressParameter<bool>("use_displaced_mesh");
  params.addClassDescription(
      "AD nodally lumped storage of equilibrium precipitated halite in the salt balance");
  return params;
}

ADImpresKinPrecipitateMassTimeDerivative::ADImpresKinPrecipitateMassTimeDerivative(
    const InputParameters & parameters)
  : ADTimeKernel(parameters),
    _halite_density(getParam<Real>("halite_density")),
    _halite_volume_fraction(getADMaterialProperty<Real>("PorousFlow_halite_volume_fraction_nodal")),
    _halite_volume_fraction_old(
        getMaterialPropertyOld<Real>("PorousFlow_halite_volume_fraction_nodal"))
{
}

ADReal
ADImpresKinPrecipitateMassTimeDerivative::computeQpResidual()
{
  return _test[_i][_qp] * _halite_density *
         (_halite_volume_fraction[_i] - _halite_volume_fraction_old[_i]) / _dt;
}
