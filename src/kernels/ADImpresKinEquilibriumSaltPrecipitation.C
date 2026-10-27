//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ADImpresKinEquilibriumSaltPrecipitation.h"
#include "BrineFluidProperties.h"

#include <algorithm>

registerADMooseObject("ImpresKinApp", ADImpresKinEquilibriumSaltPrecipitation);

InputParameters
ADImpresKinEquilibriumSaltPrecipitation::validParams()
{
  InputParameters params = ADTimeKernel::validParams();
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
      "AD conservative projection of dissolved and solid halite to equilibrium in one timestep");
  return params;
}

ADImpresKinEquilibriumSaltPrecipitation::ADImpresKinEquilibriumSaltPrecipitation(
    const InputParameters & parameters)
  : ADTimeKernel(parameters),
    _dictator(getUserObject<PorousFlowDictator>("PorousFlowDictator")),
    _liquid_phase(getParam<unsigned int>("liquid_phase")),
    _constant_solubility(getParam<Real>("solubility")),
    _use_eos_solubility(isParamValid("brine_fp")),
    _brine_fp(_use_eos_solubility ? &getUserObject<BrineFluidProperties>("brine_fp") : nullptr),
    _source_sign(getParam<Real>("source_sign")),
    _t_c2k(getParam<MooseEnum>("temperature_unit") == 0 ? 0.0 : 273.15),
    _porosity(getADMaterialProperty<Real>("PorousFlow_porosity_nodal")),
    _porosity_old(getMaterialPropertyOld<Real>("PorousFlow_porosity_nodal")),
    _saturation(getADMaterialProperty<std::vector<Real>>("PorousFlow_saturation_nodal")),
    _saturation_old(getMaterialPropertyOld<std::vector<Real>>("PorousFlow_saturation_nodal")),
    _density(getADMaterialProperty<std::vector<Real>>("PorousFlow_fluid_phase_density_nodal")),
    _density_old(getMaterialPropertyOld<std::vector<Real>>("PorousFlow_fluid_phase_density_nodal")),
    _temperature(getADMaterialProperty<Real>("PorousFlow_temperature_nodal")),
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

ADReal
ADImpresKinEquilibriumSaltPrecipitation::computeQpResidual()
{
  return -_source_sign * _test[_i][_qp] * transfer();
}

Real
ADImpresKinEquilibriumSaltPrecipitation::oldXnacl() const
{
  return _is_xnacl_nodal ? _xnacl_old[_i] : _xnacl_old[_qp];
}

Real
ADImpresKinEquilibriumSaltPrecipitation::oldSolidSalt() const
{
  return _is_solid_salt_nodal ? _solid_salt_old[_i] : _solid_salt_old[_qp];
}

ADReal
ADImpresKinEquilibriumSaltPrecipitation::solubility() const
{
  return _use_eos_solubility ? _brine_fp->haliteSolubility(_temperature[_i] + _t_c2k)
                             : ADReal(_constant_solubility);
}

Real
ADImpresKinEquilibriumSaltPrecipitation::oldDissolvedSaltMass() const
{
  return _porosity_old[_i] * _saturation_old[_i][_liquid_phase] * _density_old[_i][_liquid_phase] *
         oldXnacl();
}

ADReal
ADImpresKinEquilibriumSaltPrecipitation::requestedMassTransfer() const
{
  const ADReal equilibrium_mass =
      _porosity[_i] * _saturation[_i][_liquid_phase] * _density[_i][_liquid_phase] * solubility();
  return oldDissolvedSaltMass() - equilibrium_mass;
}

ADReal
ADImpresKinEquilibriumSaltPrecipitation::transfer() const
{
  if (_dt <= 0.0)
    return 0.0;
  const Real lower_bound = -std::max(oldSolidSalt(), 0.0);
  const ADReal requested = requestedMassTransfer();
  const ADReal transferred =
      MetaPhysicL::raw_value(requested) > lower_bound ? requested : ADReal(lower_bound);
  return transferred / _dt;
}
