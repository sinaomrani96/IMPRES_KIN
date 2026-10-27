//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ImpresKinEquilibriumSaltPrecipitation.h"
#include "BrineFluidProperties.h"

#include <algorithm>
#include <cmath>

registerMooseObject("ImpresKinApp", ImpresKinEquilibriumSaltPrecipitation);

InputParameters
ImpresKinEquilibriumSaltPrecipitation::validParams()
{
  InputParameters params = TimeKernel::validParams();
  params.addRequiredParam<UserObjectName>(
      "PorousFlowDictator", "The UserObject that holds the list of PorousFlow variable names.");
  params.addRequiredCoupledVar("xnacl", "Aqueous NaCl mass fraction");
  params.addRequiredCoupledVar("solid_salt",
                               "Immobile solid halite mass per unit bulk porous-medium volume");
  params.addRangeCheckedParam<Real>("solubility",
                                    0.0,
                                    "solubility >= 0 & solubility < 1",
                                    "Constant halite solubility mass fraction");
  params.addParam<UserObjectName>(
      "brine_fp", "BrineFluidProperties object used to compute halite solubility from temperature");
  params.addParam<unsigned int>("liquid_phase", 0, "Aqueous phase index");
  params.addParam<Real>("source_sign",
                        -1.0,
                        "Use -1 for the dissolved-salt equation and 1 for the solid-salt equation");
  MooseEnum unit_choice("Kelvin=0 Celsius=1", "Kelvin");
  params.addParam<MooseEnum>(
      "temperature_unit", unit_choice, "The unit of the temperature variable");
  params.addClassDescription(
      "Conservatively projects dissolved and solid halite to equilibrium in one timestep");
  return params;
}

ImpresKinEquilibriumSaltPrecipitation::ImpresKinEquilibriumSaltPrecipitation(
    const InputParameters & parameters)
  : TimeKernel(parameters),
    _dictator(getUserObject<PorousFlowDictator>("PorousFlowDictator")),
    _liquid_phase(getParam<unsigned int>("liquid_phase")),
    _constant_solubility(getParam<Real>("solubility")),
    _use_eos_solubility(isParamValid("brine_fp")),
    _brine_fp(_use_eos_solubility ? &getUserObject<BrineFluidProperties>("brine_fp") : nullptr),
    _source_sign(getParam<Real>("source_sign")),
    _t_c2k(getParam<MooseEnum>("temperature_unit") == 0 ? 0.0 : 273.15),
    _porosity(getMaterialProperty<Real>("PorousFlow_porosity_nodal")),
    _porosity_old(getMaterialPropertyOld<Real>("PorousFlow_porosity_nodal")),
    _dporosity_dvar(getMaterialProperty<std::vector<Real>>("dPorousFlow_porosity_nodal_dvar")),
    _saturation(getMaterialProperty<std::vector<Real>>("PorousFlow_saturation_nodal")),
    _saturation_old(getMaterialPropertyOld<std::vector<Real>>("PorousFlow_saturation_nodal")),
    _dsaturation_dvar(
        getMaterialProperty<std::vector<std::vector<Real>>>("dPorousFlow_saturation_nodal_dvar")),
    _density(getMaterialProperty<std::vector<Real>>("PorousFlow_fluid_phase_density_nodal")),
    _density_old(getMaterialPropertyOld<std::vector<Real>>("PorousFlow_fluid_phase_density_nodal")),
    _ddensity_dvar(getMaterialProperty<std::vector<std::vector<Real>>>(
        "dPorousFlow_fluid_phase_density_nodal_dvar")),
    _temperature(getMaterialProperty<Real>("PorousFlow_temperature_nodal")),
    _dtemperature_dvar(
        getMaterialProperty<std::vector<Real>>("dPorousFlow_temperature_nodal_dvar")),
    _is_xnacl_nodal(getFieldVar("xnacl", 0)->isNodal()),
    _xnacl_old(_is_xnacl_nodal ? coupledDofValuesOld("xnacl") : coupledValueOld("xnacl")),
    _xnacl_varnum(coupled("xnacl")),
    _is_solid_salt_nodal(getFieldVar("solid_salt", 0)->isNodal()),
    _solid_salt_old(_is_solid_salt_nodal ? coupledDofValuesOld("solid_salt")
                                         : coupledValueOld("solid_salt")),
    _solid_salt_varnum(coupled("solid_salt"))
{
  if (_liquid_phase >= _dictator.numPhases())
    paramError("liquid_phase", "The liquid phase index must be less than the number of phases");

  if (!_dictator.isPorousFlowVariable(_xnacl_varnum))
    paramError("xnacl", "xnacl must be listed as a PorousFlow variable in PorousFlowDictator");

  if (_dictator.isPorousFlowVariable(_solid_salt_varnum))
    paramError("solid_salt", "solid_salt must not be listed as a PorousFlow variable");

  if (!_use_eos_solubility && _constant_solubility <= 0.0)
    paramError("solubility", "Provide either a positive constant solubility or brine_fp");

  if (_source_sign != -1.0 && _source_sign != 1.0)
    paramError("source_sign", "source_sign must be either -1 or 1");
}

Real
ImpresKinEquilibriumSaltPrecipitation::computeQpResidual()
{
  return -_source_sign * _test[_i][_qp] * transfer();
}

Real
ImpresKinEquilibriumSaltPrecipitation::computeQpJacobian()
{
  if (_dictator.notPorousFlowVariable(_var.number()))
    return 0.0;

  return computeQpJac(_dictator.porousFlowVariableNum(_var.number()));
}

Real
ImpresKinEquilibriumSaltPrecipitation::computeQpOffDiagJacobian(unsigned int jvar)
{
  if (_dictator.notPorousFlowVariable(jvar))
    return 0.0;

  return computeQpJac(_dictator.porousFlowVariableNum(jvar));
}

Real
ImpresKinEquilibriumSaltPrecipitation::computeQpJac(unsigned int pvar) const
{
  if (_i != _j)
    return 0.0;

  return -_source_sign * _test[_i][_qp] * dTransfer(pvar);
}

Real
ImpresKinEquilibriumSaltPrecipitation::oldXnacl() const
{
  return _is_xnacl_nodal ? _xnacl_old[_i] : _xnacl_old[_qp];
}

Real
ImpresKinEquilibriumSaltPrecipitation::oldSolidSalt() const
{
  return _is_solid_salt_nodal ? _solid_salt_old[_i] : _solid_salt_old[_qp];
}

Real
ImpresKinEquilibriumSaltPrecipitation::solubility() const
{
  if (_use_eos_solubility)
    return _brine_fp->haliteSolubility(_temperature[_i] + _t_c2k);

  return _constant_solubility;
}

Real
ImpresKinEquilibriumSaltPrecipitation::dSolubilityDTemperature() const
{
  if (!_use_eos_solubility)
    return 0.0;

  const Real temperature = _temperature[_i] + _t_c2k;
  const Real dtemperature = 1.0e-6 * std::max(std::abs(temperature), 1.0);
  return (_brine_fp->haliteSolubility(temperature + dtemperature) -
          _brine_fp->haliteSolubility(temperature - dtemperature)) /
         (2.0 * dtemperature);
}

Real
ImpresKinEquilibriumSaltPrecipitation::oldDissolvedSaltMass() const
{
  return _porosity_old[_i] * _saturation_old[_i][_liquid_phase] * _density_old[_i][_liquid_phase] *
         oldXnacl();
}

Real
ImpresKinEquilibriumSaltPrecipitation::requestedMassTransfer() const
{
  const Real equilibrium_dissolved_mass =
      _porosity[_i] * _saturation[_i][_liquid_phase] * _density[_i][_liquid_phase] * solubility();
  return oldDissolvedSaltMass() - equilibrium_dissolved_mass;
}

Real
ImpresKinEquilibriumSaltPrecipitation::transfer() const
{
  if (_dt <= 0.0)
    return 0.0;

  const Real available_solid_mass = std::max(oldSolidSalt(), 0.0);
  const Real transferred_mass = std::max(requestedMassTransfer(), -available_solid_mass);
  return transferred_mass / _dt;
}

Real
ImpresKinEquilibriumSaltPrecipitation::dTransfer(unsigned int pvar) const
{
  if (_dt <= 0.0)
    return 0.0;

  const Real available_solid_mass = std::max(oldSolidSalt(), 0.0);
  if (requestedMassTransfer() <= -available_solid_mass)
    return 0.0;

  const Real liquid_saturation = _saturation[_i][_liquid_phase];
  const Real liquid_density = _density[_i][_liquid_phase];
  const Real x_solubility = solubility();
  const Real dsolubility = dSolubilityDTemperature() * _dtemperature_dvar[_i][pvar];

  const Real dequilibrium_dissolved_mass =
      _dporosity_dvar[_i][pvar] * liquid_saturation * liquid_density * x_solubility +
      _porosity[_i] * (_dsaturation_dvar[_i][_liquid_phase][pvar] * liquid_density * x_solubility +
                       liquid_saturation * _ddensity_dvar[_i][_liquid_phase][pvar] * x_solubility +
                       liquid_saturation * liquid_density * dsolubility);

  return -dequilibrium_dissolved_mass / _dt;
}
