//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html

#include "ImpresKinCapillaryPressureBCLeverettJ.h"

#include <cmath>

registerMooseObject("ImpresKinApp", ImpresKinCapillaryPressureBCLeverettJ);

InputParameters
ImpresKinCapillaryPressureBCLeverettJ::validParams()
{
  InputParameters params = PorousFlowCapillaryPressureBC::validParams();
  params.addRequiredRangeCheckedParam<Real>("interfacial_tension_zero",
                                            "interfacial_tension_zero > 0",
                                            "Interfacial tension before salt precipitation");
  params.addRequiredRangeCheckedParam<Real>("interfacial_tension",
                                            "interfacial_tension > 0",
                                            "Interfacial tension after salt precipitation");
  params.addRequiredRangeCheckedParam<Real>(
      "porosity_zero", "porosity_zero > 0", "Porosity before salt precipitation");
  params.addParam<MaterialPropertyName>(
      "porosity", "PorousFlow_porosity_qp", "Material property containing porosity");
  params.addRequiredRangeCheckedParam<Real>(
      "perm_zero", "perm_zero > 0", "Radial permeability before salt precipitation");
  params.addParam<MaterialPropertyName>(
      "perm", "PorousFlow_permeability_qp", "Material property containing permeability");
  params.set<bool>("log_extension") = false;
  params.addClassDescription(
      "Brooks-Corey capillary pressure scaled for changes in interfacial tension, porosity, "
      "and permeability using the Leverett-J function");
  return params;
}

ImpresKinCapillaryPressureBCLeverettJ::ImpresKinCapillaryPressureBCLeverettJ(
    const InputParameters & parameters)
  : PorousFlowCapillaryPressureBC(parameters),
    _interfacial_tension_zero(getParam<Real>("interfacial_tension_zero")),
    _interfacial_tension(getParam<Real>("interfacial_tension")),
    _porosity_zero(getParam<Real>("porosity_zero")),
    _porosity(getMaterialPropertyOld<Real>("porosity")),
    _perm_zero(getParam<Real>("perm_zero")),
    _perm(getMaterialProperty<RealTensorValue>("perm"))
{
}

Real
ImpresKinCapillaryPressureBCLeverettJ::leverettScale(unsigned qp) const
{
  const Real porosity = _porosity[qp] > 0.0 ? _porosity[qp] : _porosity_zero;
  const Real perm = _perm[qp](0, 0) > 0.0 ? _perm[qp](0, 0) : _perm_zero;

  return _interfacial_tension / _interfacial_tension_zero *
         std::sqrt(_perm_zero * porosity / (perm * _porosity_zero));
}

Real
ImpresKinCapillaryPressureBCLeverettJ::capillaryPressureCurve(Real saturation, unsigned qp) const
{
  return leverettScale(qp) * PorousFlowCapillaryPressureBC::capillaryPressureCurve(saturation, qp);
}

Real
ImpresKinCapillaryPressureBCLeverettJ::dCapillaryPressureCurve(Real saturation, unsigned qp) const
{
  return PorousFlowCapillaryPressureBC::dCapillaryPressureCurve(saturation, qp);
}

Real
ImpresKinCapillaryPressureBCLeverettJ::d2CapillaryPressureCurve(Real saturation, unsigned qp) const
{
  return PorousFlowCapillaryPressureBC::d2CapillaryPressureCurve(saturation, qp);
}

Real
ImpresKinCapillaryPressureBCLeverettJ::effectiveSaturation(Real pc, unsigned qp) const
{
  return PorousFlowCapillaryPressureBC::effectiveSaturation(pc, qp);
}

Real
ImpresKinCapillaryPressureBCLeverettJ::dEffectiveSaturation(Real pc, unsigned qp) const
{
  return PorousFlowCapillaryPressureBC::dEffectiveSaturation(pc, qp);
}

Real
ImpresKinCapillaryPressureBCLeverettJ::d2EffectiveSaturation(Real pc, unsigned qp) const
{
  return PorousFlowCapillaryPressureBC::d2EffectiveSaturation(pc, qp);
}
