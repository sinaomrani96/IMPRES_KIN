//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, see LICENSE for details

#include "ImpresKinKineticWaterEvaporationThresholdCurrentPorosity.h"

#include <algorithm>

registerMooseObject("ImpresKinApp", ImpresKinKineticWaterEvaporationThresholdCurrentPorosity);

InputParameters
ImpresKinKineticWaterEvaporationThresholdCurrentPorosity::validParams()
{
  InputParameters params = ImpresKinKineticWaterEvaporation::validParams();
  params.addClassDescription(
      "Kinetic water evaporation with hard gas-saturation activation and current porosity");
  return params;
}

ImpresKinKineticWaterEvaporationThresholdCurrentPorosity::
    ImpresKinKineticWaterEvaporationThresholdCurrentPorosity(const InputParameters & parameters)
  : ImpresKinKineticWaterEvaporation(parameters),
    _current_porosity(getMaterialProperty<Real>("PorousFlow_porosity_nodal")),
    _dcurrent_porosity_dvar(
        getMaterialProperty<std::vector<Real>>("dPorousFlow_porosity_nodal_dvar"))
{
}

bool
ImpresKinKineticWaterEvaporationThresholdCurrentPorosity::thresholdActive() const
{
  return _saturation[_i][_gas_phase] > _minimum_gas_saturation;
}

Real
ImpresKinKineticWaterEvaporationThresholdCurrentPorosity::thresholdRate() const
{
  if (!thresholdActive())
    return 0.0;

  return _rate_coefficient *
         std::max(equilibriumGasWaterMassFraction() - _mass_frac[_i][_gas_phase][_water_component],
                  0.0);
}

Real
ImpresKinKineticWaterEvaporationThresholdCurrentPorosity::computeQpResidual()
{
  const Real source = _current_porosity[_i] * _saturation[_i][_liquid_phase] *
                      _density[_i][_liquid_phase] * thresholdRate();

  return -_source_sign * _test[_i][_qp] * source;
}

Real
ImpresKinKineticWaterEvaporationThresholdCurrentPorosity::computeQpJacobian()
{
  if (_dictator.notPorousFlowVariable(_var.number()))
    return 0.0;

  return computeQpThresholdCurrentPorosityJac(_dictator.porousFlowVariableNum(_var.number()));
}

Real
ImpresKinKineticWaterEvaporationThresholdCurrentPorosity::computeQpOffDiagJacobian(
    unsigned int jvar)
{
  if (_dictator.notPorousFlowVariable(jvar))
    return 0.0;

  return computeQpThresholdCurrentPorosityJac(_dictator.porousFlowVariableNum(jvar));
}

Real
ImpresKinKineticWaterEvaporationThresholdCurrentPorosity::computeQpThresholdCurrentPorosityJac(
    unsigned int pvar)
{
  if (_i != _j)
    return 0.0;

  const Real q = thresholdRate();
  const Real undersaturation =
      equilibriumGasWaterMassFraction() - _mass_frac[_i][_gas_phase][_water_component];
  Real dq = 0.0;

  // The hard activation switch has no derivative away from its discontinuity.
  if (thresholdActive() && undersaturation > 0.0)
    dq = -_rate_coefficient * _dmass_frac_dvar[_i][_gas_phase][_water_component][pvar];

  const Real storage = _saturation[_i][_liquid_phase] * _density[_i][_liquid_phase];
  const Real dstorage = _dsaturation_dvar[_i][_liquid_phase][pvar] * _density[_i][_liquid_phase] +
                        _saturation[_i][_liquid_phase] * _ddensity_dvar[_i][_liquid_phase][pvar];

  const Real dsource = _dcurrent_porosity_dvar[_i][pvar] * storage * q +
                       _current_porosity[_i] * (dstorage * q + storage * dq);

  return -_source_sign * _test[_i][_qp] * dsource;
}
