//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html

#include "ImpresKinCapillaryPressureAux.h"

registerMooseObject("ImpresKinApp", ImpresKinCapillaryPressureAux);

InputParameters
ImpresKinCapillaryPressureAux::validParams()
{
  InputParameters params = AuxKernel::validParams();
  params.addRequiredParam<UserObjectName>(
      "capillary_pressure", "The PorousFlow capillary-pressure UserObject to evaluate");
  params.addParam<unsigned int>("liquid_phase", 0, "Index of the liquid phase");
  params.addClassDescription(
      "Outputs capillary pressure evaluated from liquid saturation by a specified "
      "PorousFlowCapillaryPressure UserObject");
  return params;
}

ImpresKinCapillaryPressureAux::ImpresKinCapillaryPressureAux(const InputParameters & parameters)
  : AuxKernel(parameters),
    _capillary_pressure(getUserObject<PorousFlowCapillaryPressure>("capillary_pressure")),
    _saturation(getMaterialProperty<std::vector<Real>>("PorousFlow_saturation_qp")),
    _liquid_phase(getParam<unsigned int>("liquid_phase"))
{
}

Real
ImpresKinCapillaryPressureAux::computeValue()
{
  if (_liquid_phase >= _saturation[_qp].size())
    mooseError(
        "Liquid phase index ", _liquid_phase, " is invalid for the saturation material property");

  return _capillary_pressure.capillaryPressure(_saturation[_qp][_liquid_phase], _qp);
}
