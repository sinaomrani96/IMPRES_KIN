//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ADImpresKinBrine.h"

registerMooseObject("ImpresKinApp", ADImpresKinBrine);

InputParameters
ADImpresKinBrine::validParams()
{
  InputParameters params = ADPorousFlowFluidPropertiesBase::validParams();
  params.addParam<UserObjectName>("water_fp", "FluidProperties UserObject for water");
  params.addCoupledVar("xnacl", 0.0, "Salt mass fraction in the brine (kg/kg)");
  params.addClassDescription("AD density and viscosity material for brine");
  return params;
}

ADImpresKinBrine::ADImpresKinBrine(const InputParameters & parameters)
  : ADPorousFlowFluidPropertiesBase(parameters),
    _brine_fp(nullptr),
    _water_fp(nullptr),
    _is_xnacl_nodal(isCoupled("xnacl") ? getFieldVar("xnacl", 0)->isNodal() : false),
    _xnacl(_nodal_material && _is_xnacl_nodal ? coupledGenericDofValue<true>("xnacl")
                                              : coupledGenericValue<true>("xnacl"))
{
  if (_compute_internal_energy || _compute_enthalpy)
    paramError("compute_internal_energy",
               "ADImpresKinBrine currently supports density and viscosity; set both "
               "compute_internal_energy and compute_enthalpy to false");

  if (parameters.isParamSetByUser("water_fp"))
  {
    _water_fp = &getUserObject<SinglePhaseFluidProperties>("water_fp");
    if (_water_fp->fluidName() != "water")
      paramError("water_fp", "A water FluidProperties UserObject must be supplied");
  }

  const std::string brine_name = name() + ":brine";
  {
    InputParameters params = _app.getFactory().getValidParams("BrineFluidProperties");
    if (parameters.isParamSetByUser("water_fp"))
      params.set<UserObjectName>("water_fp") = _water_fp->name();
    if (_tid == 0)
      _fe_problem.addUserObject("BrineFluidProperties", brine_name, params);
  }
  _brine_fp = &_fe_problem.getUserObject<BrineFluidProperties>(brine_name);
}

void
ADImpresKinBrine::initQpStatefulProperties()
{
  computeQpProperties();
}

void
ADImpresKinBrine::computeQpProperties()
{
  if (_compute_rho_mu)
    _brine_fp->rho_mu_from_p_T_X(_porepressure[_qp][_phase_num],
                                 _temperature[_qp] + _t_c2k,
                                 _xnacl[_qp],
                                 (*_density)[_qp],
                                 (*_viscosity)[_qp]);
}
