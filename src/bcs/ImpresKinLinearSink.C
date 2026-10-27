//* This file is part of the MOOSE framework
//* https://www.mooseframework.org
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html

#include "ImpresKinLinearSink.h"

registerMooseObject("ImpresKinApp", ImpresKinLinearSink);

InputParameters
ImpresKinLinearSink::validParams()
{
  InputParameters params = ImpresKinSinkPTDefiner::validParams();
  params.addRequiredParam<std::vector<Real>>(
      "pt_vals",
      "Tuple of pressure values (for the fluid_phase specified).  Must be monotonically "
      "increasing.  For heat fluxes that don't involve fluids, these are temperature "
      "values");
  params.addRequiredParam<std::vector<Real>>(
      "multipliers", "Tuple of multiplying values.  The flux values are multiplied by these.");
  params.addClassDescription("Applies a flux sink to a boundary. The base flux defined by "
                             "ImpresKinSink is multiplied by a piecewise linear function.");
  return params;
}

ImpresKinLinearSink::ImpresKinLinearSink(const InputParameters & parameters)
  : ImpresKinSinkPTDefiner(parameters),
    _sink_func(getParam<std::vector<Real>>("pt_vals"), getParam<std::vector<Real>>("multipliers"))
{
}

Real
ImpresKinLinearSink::multiplier() const
{
  return ImpresKinSink::multiplier() * _sink_func.sample(ptVar());
}

Real
ImpresKinLinearSink::dmultiplier_dvar(unsigned int pvar) const
{
  return ImpresKinSink::dmultiplier_dvar(pvar) * _sink_func.sample(ptVar()) +
         ImpresKinSink::multiplier() * _sink_func.sampleDerivative(ptVar()) * dptVar(pvar);
}
