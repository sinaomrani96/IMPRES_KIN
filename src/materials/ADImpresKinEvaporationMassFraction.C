//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ADImpresKinEvaporationMassFraction.h"

registerMooseObject("ImpresKinApp", ADImpresKinEvaporationMassFraction);

InputParameters
ADImpresKinEvaporationMassFraction::validParams()
{
  InputParameters params = PorousFlowMaterialVectorBase::validParams();
  params.addRequiredCoupledVar("xnacl", "Aqueous NaCl mass fraction");
  params.addRequiredCoupledVar("yh2o", "H2O mass fraction in the gas phase");
  params.addCoupledVar("liquid_co2", 0.0, "CO2 mass fraction stored in the liquid phase");
  params.addParam<unsigned int>("liquid_phase", 0, "Liquid phase index");
  params.addParam<unsigned int>("gas_phase", 1, "Gas phase index");
  params.addParam<unsigned int>("salt_component", 1, "Salt component index");
  params.addParam<unsigned int>("liquid_water_component", 2, "Liquid-water component index");
  params.addParam<unsigned int>("gas_water_component", 0, "Gas-water component index");
  params.addParam<unsigned int>("liquid_co2_component", 3, "Liquid-CO2 component index");
  params.addParam<unsigned int>("gas_co2_component", 3, "Gas-CO2 component index");
  params.addPrivateParam<std::string>("pf_material_type", "mass_fraction");
  params.addClassDescription(
      "AD phase mass-fraction closure for non-equilibrium CO2/brine evaporation");
  return params;
}

ADImpresKinEvaporationMassFraction::ADImpresKinEvaporationMassFraction(
    const InputParameters & parameters)
  : PorousFlowMaterialVectorBase(parameters),
    _mass_frac(declareADProperty<std::vector<std::vector<Real>>>(
        _nodal_material ? "PorousFlow_mass_frac_nodal" : "PorousFlow_mass_frac_qp")),
    _grad_mass_frac(_nodal_material ? nullptr
                                    : &declareADProperty<std::vector<std::vector<RealGradient>>>(
                                          "PorousFlow_grad_mass_frac_qp")),
    _liquid_phase(getParam<unsigned int>("liquid_phase")),
    _gas_phase(getParam<unsigned int>("gas_phase")),
    _salt_component(getParam<unsigned int>("salt_component")),
    _liquid_water_component(getParam<unsigned int>("liquid_water_component")),
    _gas_water_component(getParam<unsigned int>("gas_water_component")),
    _liquid_co2_component(getParam<unsigned int>("liquid_co2_component")),
    _gas_co2_component(getParam<unsigned int>("gas_co2_component")),
    _is_xnacl_nodal(getFieldVar("xnacl", 0)->isNodal()),
    _is_yh2o_nodal(getFieldVar("yh2o", 0)->isNodal()),
    _is_liquid_co2_nodal(isCoupled("liquid_co2") ? getFieldVar("liquid_co2", 0)->isNodal() : false),
    _xnacl(_nodal_material && _is_xnacl_nodal ? coupledGenericDofValue<true>("xnacl")
                                              : coupledGenericValue<true>("xnacl")),
    _grad_xnacl(coupledGenericGradient<true>("xnacl")),
    _yh2o(_nodal_material && _is_yh2o_nodal ? coupledGenericDofValue<true>("yh2o")
                                            : coupledGenericValue<true>("yh2o")),
    _grad_yh2o(coupledGenericGradient<true>("yh2o")),
    _liquid_co2(_nodal_material && _is_liquid_co2_nodal ? coupledGenericDofValue<true>("liquid_co2")
                                                        : coupledGenericValue<true>("liquid_co2")),
    _grad_liquid_co2(coupledGenericGradient<true>("liquid_co2"))
{
  const auto check_phase = [this](const unsigned int phase, const std::string & name)
  {
    if (phase >= _num_phases)
      paramError(name, "Phase index must be less than ", _num_phases);
  };
  const auto check_component = [this](const unsigned int component, const std::string & name)
  {
    if (component >= _num_components)
      paramError(name, "Component index must be less than ", _num_components);
  };

  check_phase(_liquid_phase, "liquid_phase");
  check_phase(_gas_phase, "gas_phase");
  check_component(_salt_component, "salt_component");
  check_component(_liquid_water_component, "liquid_water_component");
  check_component(_gas_water_component, "gas_water_component");
  check_component(_liquid_co2_component, "liquid_co2_component");
  check_component(_gas_co2_component, "gas_co2_component");
}

void
ADImpresKinEvaporationMassFraction::initQpStatefulProperties()
{
  computeQpProperties();
}

void
ADImpresKinEvaporationMassFraction::sizeProperties()
{
  _mass_frac[_qp].assign(_num_phases, std::vector<ADReal>(_num_components, 0.0));
  if (!_nodal_material)
    (*_grad_mass_frac)[_qp].assign(_num_phases, std::vector<ADRealGradient>(_num_components));
}

void
ADImpresKinEvaporationMassFraction::setMassFraction(const unsigned int phase,
                                                    const unsigned int component,
                                                    const ADReal & value,
                                                    const ADRealGradient & gradient)
{
  _mass_frac[_qp][phase][component] = value;
  if (!_nodal_material)
    (*_grad_mass_frac)[_qp][phase][component] = gradient;
}

void
ADImpresKinEvaporationMassFraction::computeQpProperties()
{
  sizeProperties();

  const ADReal xnacl = _xnacl[_qp];
  const ADReal yh2o = _yh2o[_qp];
  const ADReal liquid_co2 = _liquid_co2[_qp];
  const ADRealGradient zero;
  const ADRealGradient grad_xnacl = _nodal_material ? zero : _grad_xnacl[_qp];
  const ADRealGradient grad_yh2o = _nodal_material ? zero : _grad_yh2o[_qp];
  const ADRealGradient grad_liquid_co2 = _nodal_material ? zero : _grad_liquid_co2[_qp];

  setMassFraction(_liquid_phase, _salt_component, xnacl, grad_xnacl);
  setMassFraction(_liquid_phase, _liquid_water_component, 1.0 - xnacl, -grad_xnacl);
  setMassFraction(_liquid_phase, _liquid_co2_component, liquid_co2, grad_liquid_co2);
  setMassFraction(_gas_phase, _gas_water_component, yh2o, grad_yh2o);
  setMassFraction(_gas_phase, _gas_co2_component, 1.0 - yh2o, -grad_yh2o);
}
