//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ImpresKinCapillaryPressureBCLeverettJSmoothLagged.h"

#include <cmath>

registerMooseObject("ImpresKinApp", ImpresKinCapillaryPressureBCLeverettJSmoothLagged);

InputParameters
ImpresKinCapillaryPressureBCLeverettJSmoothLagged::validParams()
{
  InputParameters params = PorousFlowCapillaryPressureBC::validParams();
  params.addRequiredRangeCheckedParam<Real>(
      "interfacial_tension_zero", "interfacial_tension_zero > 0", "Reference interfacial tension");
  params.addRequiredRangeCheckedParam<Real>(
      "interfacial_tension", "interfacial_tension > 0", "Current interfacial tension");
  params.addRequiredRangeCheckedParam<Real>(
      "porosity_zero", "porosity_zero > 0", "Reference porosity");
  params.addParam<MaterialPropertyName>(
      "porosity", "PorousFlow_porosity_qp", "Material property containing porosity");
  params.addRequiredRangeCheckedParam<Real>(
      "perm_zero", "perm_zero > 0", "Reference radial permeability");
  params.addParam<MaterialPropertyName>(
      "perm", "PorousFlow_permeability_qp", "Material property containing permeability");
  params.set<bool>("log_extension") = true;
  params.addClassDescription(
      "Smooth Brooks-Corey capillary pressure scaled by a Leverett-J multiplier evaluated from "
      "the previous converged porosity and permeability");
  return params;
}

ImpresKinCapillaryPressureBCLeverettJSmoothLagged::
    ImpresKinCapillaryPressureBCLeverettJSmoothLagged(const InputParameters & parameters)
  : PorousFlowCapillaryPressureBC(parameters),
    _interfacial_tension_zero(getParam<Real>("interfacial_tension_zero")),
    _interfacial_tension(getParam<Real>("interfacial_tension")),
    _porosity_zero(getParam<Real>("porosity_zero")),
    _porosity_old(getMaterialPropertyOld<Real>("porosity")),
    _perm_zero(getParam<Real>("perm_zero")),
    _perm_old(getMaterialPropertyOld<RealTensorValue>("perm"))
{
}

void
ImpresKinCapillaryPressureBCLeverettJSmoothLagged::initialSetup()
{
  if (_log_ext)
  {
    _sat_ext = extensionSaturation();
    _pc_ext = PorousFlowCapillaryPressureBC::capillaryPressureCurve(_sat_ext);
    _slope_ext = (std::log10(_pc_ext) - std::log10(_pc_max)) / _sat_ext;
  }
}

Real
ImpresKinCapillaryPressureBCLeverettJSmoothLagged::leverettScale(unsigned qp) const
{
  const Real porosity = _porosity_old[qp] > 0.0 ? _porosity_old[qp] : _porosity_zero;
  const Real permeability = _perm_old[qp](0, 0) > 0.0 ? _perm_old[qp](0, 0) : _perm_zero;

  return _interfacial_tension / _interfacial_tension_zero *
         std::sqrt(_perm_zero * porosity / (permeability * _porosity_zero));
}

Real
ImpresKinCapillaryPressureBCLeverettJSmoothLagged::capillaryPressure(Real saturation,
                                                                     unsigned qp) const
{
  return leverettScale(qp) * PorousFlowCapillaryPressure::capillaryPressure(saturation, qp);
}

ADReal
ImpresKinCapillaryPressureBCLeverettJSmoothLagged::capillaryPressure(const ADReal & saturation,
                                                                     unsigned qp) const
{
  ADReal result = capillaryPressure(saturation.value(), qp);
  result.derivatives() = saturation.derivatives() * dCapillaryPressure(saturation.value(), qp);
  return result;
}

Real
ImpresKinCapillaryPressureBCLeverettJSmoothLagged::dCapillaryPressure(Real saturation,
                                                                      unsigned qp) const
{
  return leverettScale(qp) * PorousFlowCapillaryPressure::dCapillaryPressure(saturation, qp);
}

ADReal
ImpresKinCapillaryPressureBCLeverettJSmoothLagged::dCapillaryPressure(const ADReal & saturation,
                                                                      unsigned qp) const
{
  ADReal result = dCapillaryPressure(saturation.value(), qp);
  result.derivatives() = saturation.derivatives() * d2CapillaryPressure(saturation.value(), qp);
  return result;
}

Real
ImpresKinCapillaryPressureBCLeverettJSmoothLagged::d2CapillaryPressure(Real saturation,
                                                                       unsigned qp) const
{
  return leverettScale(qp) * PorousFlowCapillaryPressure::d2CapillaryPressure(saturation, qp);
}

Real
ImpresKinCapillaryPressureBCLeverettJSmoothLagged::effectiveSaturation(Real pc, unsigned qp) const
{
  const Real unscaled_pc = pc / leverettScale(qp);

  if (_log_ext && unscaled_pc > _pc_ext)
  {
    const Real saturation = _sat_ext + std::log10(unscaled_pc / _pc_ext) / _slope_ext;
    return effectiveSaturationFromSaturation(saturation);
  }

  return PorousFlowCapillaryPressureBC::effectiveSaturation(unscaled_pc, qp);
}

Real
ImpresKinCapillaryPressureBCLeverettJSmoothLagged::dEffectiveSaturation(Real pc, unsigned qp) const
{
  const Real scale = leverettScale(qp);
  const Real unscaled_pc = pc / scale;

  if (_log_ext && unscaled_pc > _pc_ext)
    return _dseff_ds / (_slope_ext * _log10 * pc);

  return PorousFlowCapillaryPressureBC::dEffectiveSaturation(unscaled_pc, qp) / scale;
}

Real
ImpresKinCapillaryPressureBCLeverettJSmoothLagged::d2EffectiveSaturation(Real pc, unsigned qp) const
{
  const Real scale = leverettScale(qp);
  const Real unscaled_pc = pc / scale;

  if (_log_ext && unscaled_pc > _pc_ext)
    return -_dseff_ds / (_slope_ext * _log10 * pc * pc);

  return PorousFlowCapillaryPressureBC::d2EffectiveSaturation(unscaled_pc, qp) / (scale * scale);
}
