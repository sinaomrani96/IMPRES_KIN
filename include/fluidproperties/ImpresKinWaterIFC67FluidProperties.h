//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "SinglePhaseFluidProperties.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Woverloaded-virtual"

/**
 * Water and steam properties from the 1967 IFC formulation used by TOUGH.
 *
 * This implementation contains IFC-67 subregion 1 (compressed water),
 * subregion 2 (superheated steam), and subregion 6 (the saturation curve).
 */
class ImpresKinWaterIFC67FluidProperties : public SinglePhaseFluidProperties
{
public:
  static InputParameters validParams();

  ImpresKinWaterIFC67FluidProperties(const InputParameters & parameters);

  std::string fluidName() const override;
  Real molarMass() const override;
  Real criticalPressure() const override;
  Real criticalTemperature() const override;
  Real criticalDensity() const override;
  Real triplePointPressure() const override;
  Real triplePointTemperature() const override;

  Real rho_from_p_T(Real pressure, Real temperature) const override;
  void rho_from_p_T(
      Real pressure, Real temperature, Real & rho, Real & drho_dp, Real & drho_dT) const override;
  using SinglePhaseFluidProperties::rho_from_p_T;

  Real h_from_p_T(Real pressure, Real temperature) const override;
  void
  h_from_p_T(Real pressure, Real temperature, Real & h, Real & dh_dp, Real & dh_dT) const override;
  using SinglePhaseFluidProperties::h_from_p_T;

  Real e_from_p_T(Real pressure, Real temperature) const override;
  void
  e_from_p_T(Real pressure, Real temperature, Real & e, Real & de_dp, Real & de_dT) const override;
  using SinglePhaseFluidProperties::e_from_p_T;

  Real mu_from_p_T(Real pressure, Real temperature) const override;
  void mu_from_p_T(
      Real pressure, Real temperature, Real & mu, Real & dmu_dp, Real & dmu_dT) const override;
  using SinglePhaseFluidProperties::mu_from_p_T;

  Real mu_from_rho_T(Real density, Real temperature) const override;
  void mu_from_rho_T(
      Real density, Real temperature, Real & mu, Real & dmu_drho, Real & dmu_dT) const override;
  using SinglePhaseFluidProperties::mu_from_rho_T;

  Real cp_from_p_T(Real pressure, Real temperature) const override;
  void cp_from_p_T(
      Real pressure, Real temperature, Real & cp, Real & dcp_dp, Real & dcp_dT) const override;
  using SinglePhaseFluidProperties::cp_from_p_T;

  Real vaporPressure(Real temperature) const override;
  void vaporPressure(Real temperature, Real & psat, Real & dpsat_dT) const override;
  using SinglePhaseFluidProperties::vaporPressure;

  Real vaporTemperature(Real pressure) const override;
  void vaporTemperature(Real pressure, Real & Tsat, Real & dTsat_dp) const override;
  using SinglePhaseFluidProperties::vaporTemperature;

  Real T_from_p_h(Real pressure, Real enthalpy) const override;
  void
  T_from_p_h(Real pressure, Real enthalpy, Real & T, Real & dT_dp, Real & dT_dh) const override;
  using SinglePhaseFluidProperties::T_from_p_h;

protected:
  bool isLiquid(Real pressure, Real temperature) const;
  void checkPressureTemperature(Real pressure, Real temperature) const;

  Real phaseEnthalpy(Real pressure, Real temperature, bool liquid) const;
  void phaseEnthalpy(Real pressure,
                     Real temperature,
                     bool liquid,
                     Real & enthalpy,
                     Real & dh_dp,
                     Real & dh_dT) const;

  Real
  temperatureFromPH(Real pressure, Real enthalpy, bool & liquid, bool & on_saturation_curve) const;
};

#pragma GCC diagnostic pop
