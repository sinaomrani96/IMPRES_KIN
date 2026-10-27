//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ImpresKinCapillaryPressureBCPP.h"
#include "PorousFlowBrooksCorey.h"

registerMooseObject("ImpresKinApp", ImpresKinCapillaryPressureBCPP);

InputParameters
ImpresKinCapillaryPressureBCPP::validParams()
{
  InputParameters params = PorousFlowCapillaryPressureBC::validParams();
  params.addClassDescription(
      "Brooks-Corey capillary pressure with the inverse pressure sign used by "
      "PorousFlow2PhasePP");
  return params;
}

ImpresKinCapillaryPressureBCPP::ImpresKinCapillaryPressureBCPP(const InputParameters & parameters)
  : PorousFlowCapillaryPressureBC(parameters)
{
}

Real
ImpresKinCapillaryPressureBCPP::effectiveSaturation(Real pc, unsigned /*qp*/) const
{
  return PorousFlowBrooksCorey::effectiveSaturation(-pc, _pe, _lambda);
}

Real
ImpresKinCapillaryPressureBCPP::dEffectiveSaturation(Real pc, unsigned /*qp*/) const
{
  return -PorousFlowBrooksCorey::dEffectiveSaturation(-pc, _pe, _lambda);
}

Real
ImpresKinCapillaryPressureBCPP::d2EffectiveSaturation(Real pc, unsigned /*qp*/) const
{
  return PorousFlowBrooksCorey::d2EffectiveSaturation(-pc, _pe, _lambda);
}
