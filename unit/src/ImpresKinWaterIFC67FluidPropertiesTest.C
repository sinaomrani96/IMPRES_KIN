//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ImpresKinWaterIFC67FluidPropertiesTest.h"
#include "SinglePhaseFluidPropertiesTestUtils.h"

#include <array>
#include <utility>

TEST_F(ImpresKinWaterIFC67FluidPropertiesTest, identity)
{
  EXPECT_EQ(_fp->fluidName(), "water");
  ABS_TEST(_fp->molarMass(), 18.01534e-3, 1.0e-15);
  ABS_TEST(_fp->criticalPressure(), 22.12e6, 1.0e-8);
  ABS_TEST(_fp->criticalTemperature(), 647.3, 1.0e-12);
  ABS_TEST(_fp->criticalDensity(), 1.0 / 0.00317, 1.0e-12);
}

TEST_F(ImpresKinWaterIFC67FluidPropertiesTest, saturation)
{
  // Values from the 1967 ASME steam tables.
  REL_TEST(_fp->vaporPressure(373.15), 101325.0, 2.0e-3);

  const Real temperature = 473.15;
  const Real pressure = _fp->vaporPressure(temperature);
  REL_TEST(_fp->vaporTemperature(pressure), temperature, 1.0e-11);

  Real psat;
  Real dpsat_dT;
  _fp->vaporPressure(temperature, psat, dpsat_dT);
  const Real dT = 1.0e-4;
  const Real derivative_fd =
      (_fp->vaporPressure(temperature + dT) - _fp->vaporPressure(temperature - dT)) / (2.0 * dT);
  REL_TEST(dpsat_dT, derivative_fd, 1.0e-7);
}

TEST_F(ImpresKinWaterIFC67FluidPropertiesTest, liquidProperties)
{
  const Real pressure = 101325.0;
  const Real temperature = 293.15;

  // NIST standard conditions, also used by the PFLOTRAN IFC-67 regression test.
  REL_TEST(_fp->rho_from_p_T(pressure, temperature), 998.3, 2.0e-4);
  REL_TEST(_fp->h_from_p_T(pressure, temperature), 83.9e3, 2.0e-3);
  REL_TEST(_fp->mu_from_p_T(pressure, temperature), 1.002e-3, 2.0e-3);
  REL_TEST(_fp->cp_from_p_T(pressure, temperature), 4.18e3, 5.0e-3);

  const Real rho = _fp->rho_from_p_T(pressure, temperature);
  REL_TEST(_fp->e_from_p_T(pressure, temperature),
           _fp->h_from_p_T(pressure, temperature) - pressure / rho,
           1.0e-12);
}

TEST_F(ImpresKinWaterIFC67FluidPropertiesTest, vaporProperties)
{
  const Real pressure = 1.0e5;
  const Real temperature = 373.15;

  REL_TEST(_fp->rho_from_p_T(pressure, temperature), 0.590, 3.0e-3);
  REL_TEST(_fp->h_from_p_T(pressure, temperature), 2.676e6, 1.0e-3);
  REL_TEST(_fp->mu_from_p_T(pressure, temperature), 1.23e-5, 4.0e-2);
  REL_TEST(_fp->cp_from_p_T(pressure, temperature), 2.03e3, 2.0e-2);
}

TEST_F(ImpresKinWaterIFC67FluidPropertiesTest, derivatives)
{
  Real pressure = 5.0e6;
  Real temperature = 350.0;
  DERIV_TEST(_fp->rho_from_p_T, pressure, temperature, 1.0e-5);
  DERIV_TEST(_fp->h_from_p_T, pressure, temperature, 1.0e-5);
  DERIV_TEST(_fp->e_from_p_T, pressure, temperature, 1.0e-5);
  DERIV_TEST(_fp->mu_from_p_T, pressure, temperature, 1.0e-5);

  pressure = 1.0e5;
  temperature = 500.0;
  DERIV_TEST(_fp->rho_from_p_T, pressure, temperature, 1.0e-5);
  DERIV_TEST(_fp->h_from_p_T, pressure, temperature, 1.0e-5);
  DERIV_TEST(_fp->e_from_p_T, pressure, temperature, 1.0e-5);
  DERIV_TEST(_fp->mu_from_p_T, pressure, temperature, 1.0e-5);
}

TEST_F(ImpresKinWaterIFC67FluidPropertiesTest, temperatureFromPressureEnthalpy)
{
  for (const auto & state : std::array<std::pair<Real, Real>, 2>{{{5.0e6, 450.0}, {1.0e5, 600.0}}})
  {
    const Real pressure = state.first;
    const Real expected_temperature = state.second;
    const Real enthalpy = _fp->h_from_p_T(pressure, expected_temperature);
    REL_TEST(_fp->T_from_p_h(pressure, enthalpy), expected_temperature, 1.0e-10);
  }

  ADReal pressure = 1.0e5;
  Moose::derivInsert(pressure.derivatives(), 0, 1.0);
  ADReal enthalpy = _fp->h_from_p_T(pressure.value(), 600.0);
  Moose::derivInsert(enthalpy.derivatives(), 1, 1.0);
  const ADReal temperature = _base_fp->T_from_p_h(pressure, enthalpy);

  const Real dp = 1.0;
  const Real dh = 1.0;
  const Real dT_dp_fd = (_fp->T_from_p_h(pressure.value() + dp, enthalpy.value()) -
                         _fp->T_from_p_h(pressure.value() - dp, enthalpy.value())) /
                        (2.0 * dp);
  const Real dT_dh_fd = (_fp->T_from_p_h(pressure.value(), enthalpy.value() + dh) -
                         _fp->T_from_p_h(pressure.value(), enthalpy.value() - dh)) /
                        (2.0 * dh);

  REL_TEST(temperature.derivatives()[0], dT_dp_fd, 1.0e-5);
  REL_TEST(temperature.derivatives()[1], dT_dh_fd, 1.0e-5);
}
