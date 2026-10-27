//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ImpresKinEvaporationMassFraction.h"

registerMooseObject("ImpresKinApp", ImpresKinEvaporationMassFraction);

InputParameters
ImpresKinEvaporationMassFraction::validParams()
{
  InputParameters params = PorousFlowMaterialVectorBase::validParams();
  params.addRequiredCoupledVar("xnacl", "Aqueous NaCl mass fraction");
  params.addRequiredCoupledVar("yh2o", "H2O mass fraction in the gas phase");
  params.addCoupledVar(
      "liquid_co2",
      0.0,
      "CO2 mass fraction to store in the liquid phase without using it in the water closure");
  params.addParam<unsigned int>("liquid_phase", 0, "Liquid phase index");
  params.addParam<unsigned int>("gas_phase", 1, "Gas phase index");
  params.addParam<unsigned int>("salt_component", 1, "Salt component index");
  params.addParam<unsigned int>("liquid_water_component", 2, "Liquid water component index");
  params.addParam<unsigned int>("gas_water_component", 0, "Gas water component index");
  params.addParam<unsigned int>("liquid_co2_component", 3, "Liquid CO2 component index");
  params.addParam<unsigned int>("gas_co2_component", 3, "Gas CO2 component index");
  params.addPrivateParam<std::string>("pf_material_type", "mass_fraction");
  params.addClassDescription("Builds phase mass fractions for a non-equilibrium evaporation "
                             "formulation: liquid water is 1 - xnacl, liquid CO2 is held at a "
                             "provided value, gas water is yh2o, and gas CO2 is 1 - yh2o.");
  return params;
}

ImpresKinEvaporationMassFraction::ImpresKinEvaporationMassFraction(
    const InputParameters & parameters)
  : PorousFlowMaterialVectorBase(parameters),
    _mass_frac(_nodal_material
                   ? declareProperty<std::vector<std::vector<Real>>>("PorousFlow_mass_frac_nodal")
                   : declareProperty<std::vector<std::vector<Real>>>("PorousFlow_mass_frac_qp")),
    _grad_mass_frac(_nodal_material ? nullptr
                                    : &declareProperty<std::vector<std::vector<RealGradient>>>(
                                          "PorousFlow_grad_mass_frac_qp")),
    _dmass_frac_dvar(_nodal_material ? declareProperty<std::vector<std::vector<std::vector<Real>>>>(
                                           "dPorousFlow_mass_frac_nodal_dvar")
                                     : declareProperty<std::vector<std::vector<std::vector<Real>>>>(
                                           "dPorousFlow_mass_frac_qp_dvar")),
    _liquid_phase(getParam<unsigned int>("liquid_phase")),
    _gas_phase(getParam<unsigned int>("gas_phase")),
    _salt_component(getParam<unsigned int>("salt_component")),
    _liquid_water_component(getParam<unsigned int>("liquid_water_component")),
    _gas_water_component(getParam<unsigned int>("gas_water_component")),
    _liquid_co2_component(getParam<unsigned int>("liquid_co2_component")),
    _gas_co2_component(getParam<unsigned int>("gas_co2_component")),
    _is_xnacl_nodal(isCoupled("xnacl") ? getFieldVar("xnacl", 0)->isNodal() : false),
    _is_yh2o_nodal(isCoupled("yh2o") ? getFieldVar("yh2o", 0)->isNodal() : false),
    _is_liquid_co2_nodal(isCoupled("liquid_co2") ? getFieldVar("liquid_co2", 0)->isNodal() : false),
    _xnacl(_nodal_material && _is_xnacl_nodal ? coupledDofValues("xnacl") : coupledValue("xnacl")),
    _grad_xnacl(coupledGradient("xnacl")),
    _yh2o(_nodal_material && _is_yh2o_nodal ? coupledDofValues("yh2o") : coupledValue("yh2o")),
    _grad_yh2o(coupledGradient("yh2o")),
    _liquid_co2(_nodal_material && _is_liquid_co2_nodal ? coupledDofValues("liquid_co2")
                                                        : coupledValue("liquid_co2")),
    _grad_liquid_co2(coupledGradient("liquid_co2")),
    _xnacl_var_num(isCoupled("xnacl") && _dictator.isPorousFlowVariable(coupled("xnacl"))
                       ? _dictator.porousFlowVariableNum(coupled("xnacl"))
                       : _num_var),
    _yh2o_var_num(isCoupled("yh2o") && _dictator.isPorousFlowVariable(coupled("yh2o"))
                      ? _dictator.porousFlowVariableNum(coupled("yh2o"))
                      : _num_var),
    _liquid_co2_var_num(isCoupled("liquid_co2") &&
                                _dictator.isPorousFlowVariable(coupled("liquid_co2"))
                            ? _dictator.porousFlowVariableNum(coupled("liquid_co2"))
                            : _num_var)
{
  if (_num_phases < 2)
    paramError("gas_phase", "This material requires at least two fluid phases");

  const auto checkPhase = [this](const unsigned int phase, const std::string & param_name)
  {
    if (phase >= _num_phases)
      paramError(param_name,
                 "The phase index must be less than the Dictator's number of phases: ",
                 _num_phases);
  };

  const auto checkComponent = [this](const unsigned int component, const std::string & param_name)
  {
    if (component >= _num_components)
      paramError(param_name,
                 "The component index must be less than the Dictator's number of components: ",
                 _num_components);
  };

  checkPhase(_liquid_phase, "liquid_phase");
  checkPhase(_gas_phase, "gas_phase");
  checkComponent(_salt_component, "salt_component");
  checkComponent(_liquid_water_component, "liquid_water_component");
  checkComponent(_gas_water_component, "gas_water_component");
  checkComponent(_liquid_co2_component, "liquid_co2_component");
  checkComponent(_gas_co2_component, "gas_co2_component");

  if (_liquid_phase == _gas_phase)
    paramError("gas_phase", "gas_phase must be different from liquid_phase");
  if (_liquid_water_component == _salt_component)
    paramError("liquid_water_component", "liquid water and salt must be different components");
  if (_liquid_co2_component == _salt_component || _liquid_co2_component == _liquid_water_component)
    paramError("liquid_co2_component",
               "liquid CO2 must be different from liquid water and salt components");
  if (_gas_water_component == _gas_co2_component)
    paramError("gas_co2_component", "gas CO2 and gas water must be different components");
}

void
ImpresKinEvaporationMassFraction::initQpStatefulProperties()
{
  computeQpProperties();
}

void
ImpresKinEvaporationMassFraction::sizeProperties()
{
  _mass_frac[_qp].assign(_num_phases, std::vector<Real>(_num_components, 0.0));
  _dmass_frac_dvar[_qp].assign(
      _num_phases,
      std::vector<std::vector<Real>>(_num_components, std::vector<Real>(_num_var, 0.0)));

  if (!_nodal_material)
    (*_grad_mass_frac)[_qp].assign(_num_phases, std::vector<RealGradient>(_num_components));
}

void
ImpresKinEvaporationMassFraction::setMassFraction(const unsigned int phase,
                                                  const unsigned int component,
                                                  const Real value,
                                                  const RealGradient & gradient)
{
  _mass_frac[_qp][phase][component] = value;

  if (!_nodal_material)
    (*_grad_mass_frac)[_qp][phase][component] = gradient;
}

void
ImpresKinEvaporationMassFraction::addDerivative(const unsigned int phase,
                                                const unsigned int component,
                                                const unsigned int var,
                                                const Real value)
{
  if (var < _num_var)
    _dmass_frac_dvar[_qp][phase][component][var] += value;
}

void
ImpresKinEvaporationMassFraction::computeQpProperties()
{
  sizeProperties();

  const Real xnacl = _xnacl[_qp];
  const Real yh2o = _yh2o[_qp];
  const Real liquid_co2 = _liquid_co2[_qp];
  const RealGradient grad_xnacl = _nodal_material ? RealGradient() : _grad_xnacl[_qp];
  const RealGradient grad_yh2o = _nodal_material ? RealGradient() : _grad_yh2o[_qp];
  const RealGradient grad_liquid_co2 = _nodal_material ? RealGradient() : _grad_liquid_co2[_qp];

  setMassFraction(_liquid_phase, _salt_component, xnacl, grad_xnacl);
  addDerivative(_liquid_phase, _salt_component, _xnacl_var_num, 1.0);

  setMassFraction(_liquid_phase, _liquid_water_component, 1.0 - xnacl, -grad_xnacl);
  addDerivative(_liquid_phase, _liquid_water_component, _xnacl_var_num, -1.0);

  setMassFraction(_liquid_phase, _liquid_co2_component, liquid_co2, grad_liquid_co2);
  addDerivative(_liquid_phase, _liquid_co2_component, _liquid_co2_var_num, 1.0);

  setMassFraction(_gas_phase, _gas_water_component, yh2o, grad_yh2o);
  addDerivative(_gas_phase, _gas_water_component, _yh2o_var_num, 1.0);

  setMassFraction(_gas_phase, _gas_co2_component, 1.0 - yh2o, -grad_yh2o);
  addDerivative(_gas_phase, _gas_co2_component, _yh2o_var_num, -1.0);
}
