//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ImpresKinKineticSaltPrecipitationCurrentPorosity.h"

registerMooseObject("ImpresKinApp", ImpresKinKineticSaltPrecipitationCurrentPorosity);

InputParameters
ImpresKinKineticSaltPrecipitationCurrentPorosity::validParams()
{
  InputParameters params = ImpresKinKineticSaltPrecipitation::validParams();
  params.addClassDescription(
      "Reversible kinetic halite precipitation and dissolution using current porosity");
  return params;
}

ImpresKinKineticSaltPrecipitationCurrentPorosity::ImpresKinKineticSaltPrecipitationCurrentPorosity(
    const InputParameters & parameters)
  : ImpresKinKineticSaltPrecipitation(parameters),
    _current_porosity(getMaterialProperty<Real>("PorousFlow_porosity_nodal")),
    _dcurrent_porosity_dvar(
        getMaterialProperty<std::vector<Real>>("dPorousFlow_porosity_nodal_dvar"))
{
}

Real
ImpresKinKineticSaltPrecipitationCurrentPorosity::computeQpResidual()
{
  return -_source_sign * _test[_i][_qp] * netTransferCurrentPorosity();
}

Real
ImpresKinKineticSaltPrecipitationCurrentPorosity::computeQpJacobian()
{
  if (_dictator.isPorousFlowVariable(_var.number()))
    return computeQpCurrentPorosityJac(_dictator.porousFlowVariableNum(_var.number()));

  if (_var.number() == _solid_salt_varnum)
    return computeQpSolidSaltJac();

  return 0.0;
}

Real
ImpresKinKineticSaltPrecipitationCurrentPorosity::computeQpOffDiagJacobian(unsigned int jvar)
{
  if (_dictator.isPorousFlowVariable(jvar))
    return computeQpCurrentPorosityJac(_dictator.porousFlowVariableNum(jvar));

  if (jvar == _solid_salt_varnum)
    return computeQpSolidSaltJac();

  return 0.0;
}

Real
ImpresKinKineticSaltPrecipitationCurrentPorosity::computeQpCurrentPorosityJac(
    unsigned int pvar) const
{
  if (_i != _j)
    return 0.0;

  const Real x = xnacl();
  const Real x_solubility = solubility();
  const Real supersaturation = x - x_solubility;
  const Real undersaturation = 1.0 - x / x_solubility;
  const Real dx = pvar == _xvar ? 1.0 : 0.0;
  const Real dsolubility = dSolubilityDTemperature() * _dtemperature_dvar[_i][pvar];

  Real dprecipitation_rate = 0.0;
  if (supersaturation > 0.0)
    dprecipitation_rate = _rate_coefficient * (dx - dsolubility);

  const Real storage = _saturation[_i][_liquid_phase] * _density[_i][_liquid_phase];
  const Real dstorage = _dsaturation_dvar[_i][_liquid_phase][pvar] * _density[_i][_liquid_phase] +
                        _saturation[_i][_liquid_phase] * _ddensity_dvar[_i][_liquid_phase][pvar];

  const Real dprecipitation =
      _dcurrent_porosity_dvar[_i][pvar] * storage * precipitationRate() +
      _current_porosity[_i] * (dstorage * precipitationRate() + storage * dprecipitation_rate);

  Real ddissolution = 0.0;
  if (undersaturation > 0.0 && solidSalt() > 0.0)
  {
    const Real dundersaturation =
        -dx / x_solubility + x * dsolubility / (x_solubility * x_solubility);
    ddissolution = _dissolution_rate_coefficient * solidSalt() *
                   (_dsaturation_dvar[_i][_liquid_phase][pvar] * undersaturation +
                    _saturation[_i][_liquid_phase] * dundersaturation);
  }

  return -_source_sign * _test[_i][_qp] * (dprecipitation - ddissolution);
}

Real
ImpresKinKineticSaltPrecipitationCurrentPorosity::netTransferCurrentPorosity() const
{
  const Real precipitation = _current_porosity[_i] * _saturation[_i][_liquid_phase] *
                             _density[_i][_liquid_phase] * precipitationRate();
  return precipitation - dissolutionRate();
  // return precipitation;
}
