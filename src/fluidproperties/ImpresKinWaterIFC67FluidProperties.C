//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ImpresKinWaterIFC67FluidProperties.h"

#include "libmesh/utility.h"

#include <array>
#include <cmath>

registerMooseObject("ImpresKinApp", ImpresKinWaterIFC67FluidProperties);

namespace
{
constexpr Real molar_mass = 18.01534e-3;
constexpr Real critical_temperature = 647.3;
constexpr Real critical_pressure = 22.12e6;
constexpr Real critical_volume = 0.00317;
constexpr Real minimum_temperature = 273.15;
constexpr Real liquid_maximum_temperature = 623.15;
constexpr Real maximum_temperature = 1073.15;
constexpr Real maximum_pressure = 100.0e6;

template <typename T>
struct IFC67State
{
  T density;
  T enthalpy;
};

template <typename T>
T
saturationPressure(const T & temperature)
{
  using std::exp;

  static constexpr std::array<Real, 9> a = {{-7.691234564,
                                             -26.08023696,
                                             -168.1706546,
                                             64.23285504,
                                             -118.9646225,
                                             4.167117320,
                                             20.97506760,
                                             1.0e9,
                                             6.0}};

  const T theta = temperature / critical_temperature;
  const T u = 1.0 - theta;
  const T u2 = u * u;
  const T sc = u * (a[0] + u * (a[1] + u * (a[2] + u * (a[3] + u * a[4]))));
  const T e1 = theta * (1.0 + a[5] * u + a[6] * u2);
  const T e2 = u / (a[7] * u2 + a[8]);

  return critical_pressure * exp(sc / e1 - e2);
}

template <typename T>
IFC67State<T>
liquidState(const T & pressure, const T & temperature)
{
  using std::pow;
  using std::sqrt;

  static constexpr std::array<Real, 23> aa = {
      {6.824687741e3,  -5.422063673e2,  -2.096666205e4,  3.941286787e4,  -6.733277739e4,
       9.902381028e4,  -1.093911774e5,  8.590841667e4,   -4.511168742e4, 1.418138926e4,
       -2.017271113e3, 7.982692717,     -2.616571843e-2, 1.522411790e-3, 2.284279054e-2,
       2.421647003e2,  1.269716088e-10, 2.074838328e-7,  2.174020350e-8, 1.105710498e-9,
       1.293441934e1,  1.308119072e-5,  6.047626338e-14}};
  static constexpr std::array<Real, 12> a = {{8.438375405e-1,
                                              5.362162162e-4,
                                              1.72,
                                              7.342278489e-2,
                                              4.975858870e-2,
                                              6.537154300e-1,
                                              1.15e-6,
                                              1.5108e-5,
                                              1.4188e-1,
                                              7.002753165,
                                              2.995284926e-4,
                                              2.04e-1}};

  const T theta = temperature / critical_temperature;
  const T theta2 = theta * theta;
  const T theta18 = pow(theta, 18);
  const T theta20 = theta18 * theta2;
  const T beta = pressure / critical_pressure;
  const T beta2 = beta * beta;
  const T beta4 = beta2 * beta2;

  const T yy = 1.0 - a[0] * theta2 - a[1] * pow(theta, -6);
  const T radical = a[2] * yy * yy - 2.0 * (a[3] * theta - a[4] * beta);
  const T xx = sqrt(radical);
  const T zz = yy + xx;
  const T u1 = aa[11] * a[4] * pow(zz, -5.0 / 17.0);
  const T u2 = 1.0 / (a[7] + pow(theta, 11));
  const T u3 = aa[17] + (2.0 * aa[18] + 3.0 * aa[19] * beta) * beta;
  const T u4 = 1.0 / (a[6] + theta18 * theta);
  const T u5 = pow(a[9] + beta, -4);
  const T u6 = a[10] - 3.0 * u5;
  const T u7 = aa[20] * theta18 * (a[8] + theta2);
  const T u8 = aa[15] * pow(a[5] - theta, 9);

  const T reduced_volume = u1 + aa[12] + theta * (aa[13] + aa[14] * theta) + u8 * (a[5] - theta) +
                           aa[16] * u4 - u2 * u3 - u6 * u7 +
                           (3.0 * aa[21] * (a[11] - theta) + 4.0 * aa[22] * beta / theta20) * beta2;

  const T y_theta = 6.0 * a[1] * pow(theta, -7) - 2.0 * a[0] * theta;
  const T term1 = aa[0] * theta;

  T term2 = -aa[1];
  for (const auto i : libMesh::make_range(std::size_t(3), std::size_t(11)))
    term2 += (i - 2.0) * aa[i] * pow(theta, static_cast<int>(i - 1));

  const T v0 = u1 / a[4];
  const T v2 = 17.0 * (zz / 29.0 - yy / 12.0) + 5.0 * theta * y_theta / 12.0;
  const T v3 = a[3] * theta - (a[2] - 1.0) * theta * yy * y_theta;
  const T term3 = v0 * (zz * v2 + v3);

  const T v20 = a[5] - theta;
  const T v40 = a[6] + pow(theta, 19);
  const T term4p = aa[12] - aa[14] * theta2 + aa[15] * (9.0 * theta + a[5]) * pow(v20, 9) +
                   aa[16] * (a[6] + 20.0 * pow(theta, 19)) / (v40 * v40);
  const T term4 = term4p * beta;

  const T v1_3 = beta * (aa[17] + aa[18] * beta + aa[19] * beta2);
  const T v4_3 = 1.0 / (a[7] + pow(theta, 11));
  const T term5 = v1_3 * (12.0 * pow(theta, 11) + a[7]) * v4_3 * v4_3;

  const T v1_4 = pow(a[9] + beta, -3) + a[10] * beta;
  const T term6 = v1_4 * aa[20] * theta18 * (17.0 * a[8] + 19.0 * theta2);

  const T term7 = 21.0 * aa[22] * beta4 / theta20 + aa[21] * a[11] * beta2 * beta;

  return {1.0 / (critical_volume * reduced_volume),
          (term1 - term2 + term3 + term4 - term5 + term6 + term7) * critical_pressure *
              critical_volume};
}

template <typename T>
IFC67State<T>
vaporState(const T & pressure, const T & temperature)
{
  using std::exp;
  using std::pow;

  static constexpr std::array<unsigned int, 8> n = {{2, 3, 2, 2, 3, 2, 2, 2}};
  static constexpr std::array<unsigned int, 8> l = {{0, 0, 0, 0, 0, 1, 1, 2}};
  static constexpr std::array<std::array<unsigned int, 8>, 2> x = {
      {{{0, 0, 0, 0, 0, 14, 19, 54}}, {{0, 0, 0, 0, 0, 0, 0, 27}}}};
  static constexpr std::array<std::array<unsigned int, 8>, 3> z = {
      {{{13, 18, 18, 25, 32, 12, 24, 24}},
       {{3, 2, 10, 14, 28, 11, 18, 14}},
       {{0, 1, 0, 0, 24, 0, 0, 0}}}};
  static constexpr std::array<std::array<Real, 8>, 2> b = {
      {{{0.76333333333, 0.0, 0.0, 0.0, 0.0, 0.4006073948, 0.08636081627, -0.8532322921}},
       {{0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.3460208861}}}};
  // IFC bb(i,j), stored by j so that the published Fortran DATA ordering is visible.
  static constexpr std::array<std::array<Real, 10>, 7> bb = {
      {{{16.83599274, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 193.6587558}},
       {{28.56067796,
         0.06670375918,
         0.08390104328,
         0.4520918904,
         -0.5975336707,
         0.5958051609,
         0.1190610271,
         0.1683998803,
         0.006552390126,
         -1388.522425}},
       {{-54.38923329,
         1.388983801,
         0.02614670893,
         0.1069036614,
         -0.08847535804,
         -0.5159303373,
         -0.09867174132,
         -0.05809438001,
         0.0005710218649,
         4126.607219}},
       {{0.4330662834, 0.0, -0.03373439453, 0.0, 0.0, 0.2075021122, 0.0, 0.0, 0.0, -6508.211677}},
       {{-0.6547711697, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 5745.984054}},
       {{0.08565182058, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -2693.088365}},
       {{0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 523.5718623}}}};

  constexpr Real xi1 = 4.260321148;
  constexpr Real xl0 = 15.74373327;
  constexpr Real xl1 = -34.17061978;
  constexpr Real xl2 = 19.31380707;

  const T theta = temperature / critical_temperature;
  const T beta = pressure / critical_pressure;
  const T inv_beta = 1.0 / beta;
  const T exponential = exp(b[0][0] * (1.0 - theta));

  std::array<T, 8> sum_bx;
  for (const auto i : libMesh::index_range(sum_bx))
  {
    sum_bx[i] = 0.0;
    for (const auto j : libMesh::make_range(n[i]))
      sum_bx[i] += bb[j + 1][i + 1] * pow(exponential, static_cast<int>(z[j][i]));
  }

  const T density_term1 = xi1 * theta * inv_beta;
  const T density_term2 =
      sum_bx[0] +
      beta * (2.0 * sum_bx[1] +
              beta * (3.0 * sum_bx[2] + beta * (4.0 * sum_bx[3] + 5.0 * beta * sum_bx[4])));

  T density_term3 = 0.0;
  for (const auto i : libMesh::make_range(std::size_t(5), std::size_t(8)))
  {
    T sum2 = 0.0;
    for (const auto j : libMesh::make_range(l[i]))
      sum2 += b[j][i] * pow(exponential, static_cast<int>(x[j][i]));

    const Real fi = i + 1.0;
    const T f1 = (fi - 2.0) * pow(beta, -static_cast<int>(i));
    const T f2 = pow(beta, static_cast<int>(2 - fi));
    density_term3 += f1 * sum_bx[i] / ((f2 + sum2) * (f2 + sum2));
  }

  T density_term4 = bb[0][9];
  for (const auto j : libMesh::make_range(std::size_t(1), std::size_t(7)))
    density_term4 += bb[j][9] * pow(exponential, static_cast<int>(j));

  const T betal = xl0 + theta * (xl1 + xl2 * theta);
  density_term4 *= 11.0 * pow(beta / betal, 10);

  const T reduced_volume = density_term1 - density_term2 - density_term3 + density_term4;

  const T enthalpy_term1 = bb[0][0] * theta;
  T enthalpy_term2 = 0.0;
  for (const auto i : libMesh::make_range(std::size_t(1), std::size_t(6)))
    enthalpy_term2 += bb[i][0] * (static_cast<Real>(i) - 2.0) * pow(theta, static_cast<int>(i - 1));

  T enthalpy_term3 = 0.0;
  T beta_power = 1.0;
  for (const auto i : libMesh::make_range(std::size_t(5)))
  {
    beta_power *= beta;
    T sum = 0.0;
    for (const auto j : libMesh::make_range(n[i]))
      sum += bb[j + 1][i + 1] * (1.0 + z[j][i] * b[0][0] * theta) *
             pow(exponential, static_cast<int>(z[j][i]));
    enthalpy_term3 += beta_power * sum;
  }

  T enthalpy_term4 = 0.0;
  for (const auto i : libMesh::make_range(std::size_t(5), std::size_t(8)))
  {
    T sum_x = 0.0;
    T sum_b = 0.0;
    for (const auto j : libMesh::make_range(l[i]))
    {
      const T value = b[j][i] * pow(exponential, static_cast<int>(x[j][i]));
      sum_x += x[j][i] * value;
      sum_b += value;
    }

    const T inv_denominator = 1.0 / (pow(beta, static_cast<int>(1 - i)) + sum_b);
    const T u2 = 1.0 - b[0][0] * theta * sum_x * inv_denominator;
    const T u3 = b[0][0] * theta;

    T sum = 0.0;
    for (const auto j : libMesh::make_range(n[i]))
      sum += bb[j + 1][i + 1] * pow(exponential, static_cast<int>(z[j][i])) * (u2 + z[j][i] * u3);
    enthalpy_term4 += sum * inv_denominator;
  }

  const T betal_prime = xl1 + 2.0 * xl2 * theta;
  const T u1 = 10.0 * betal_prime / betal;
  T enthalpy_term5 = (1.0 + theta * u1) * bb[0][9];
  for (const auto i : libMesh::make_range(std::size_t(1), std::size_t(7)))
    enthalpy_term5 +=
        (1.0 + theta * (u1 + i * b[0][0])) * bb[i][9] * pow(exponential, static_cast<int>(i));
  enthalpy_term5 *= beta * pow(beta / betal, 10);

  const T reduced_enthalpy =
      enthalpy_term1 - enthalpy_term2 - enthalpy_term3 - enthalpy_term4 + enthalpy_term5;

  return {1.0 / (critical_volume * reduced_volume),
          reduced_enthalpy * critical_pressure * critical_volume};
}

template <typename T>
T
viscosity(const T & density, const T & temperature)
{
  using std::exp;
  using std::pow;
  using std::sqrt;

  static constexpr std::array<Real, 4> av = {{0.0181583, 0.0177624, 0.0105287, -0.0036744}};
  static constexpr std::array<std::array<Real, 5>, 6> bv = {
      {{{0.501938, 0.235622, -0.274637, 0.145831, -0.0270448}},
       {{0.162888, 0.789393, -0.743539, 0.263129, -0.0253093}},
       {{-0.130356, 0.673665, -0.959456, 0.347247, -0.0267758}},
       {{0.907919, 1.207552, -0.687343, 0.213486, -0.0822904}},
       {{-0.551119, 0.0670665, -0.497089, 0.100754, 0.0602253}},
       {{0.146543, -0.084337, 0.195286, -0.032932, -0.0202595}}}};

  const T inverse_reduced_temperature = 647.27 / temperature;
  const T temperature_delta = inverse_reduced_temperature - 1.0;
  const T dilute_denominator =
      av[0] +
      inverse_reduced_temperature *
          (av[1] + inverse_reduced_temperature * (av[2] + inverse_reduced_temperature * av[3]));
  const T dilute_viscosity = 1.0e-6 / (sqrt(inverse_reduced_temperature) * dilute_denominator);

  const T reduced_density = density / 317.763;
  const T density_delta = reduced_density - 1.0;
  T sum = 0.0;
  for (const auto i : libMesh::index_range(bv))
  {
    T density_polynomial = 0.0;
    for (const auto j : libMesh::index_range(bv[i]))
      density_polynomial += bv[i][j] * pow(density_delta, static_cast<int>(j));
    sum += density_polynomial * pow(temperature_delta, static_cast<int>(i));
  }

  return dilute_viscosity * exp(reduced_density * sum);
}
}

InputParameters
ImpresKinWaterIFC67FluidProperties::validParams()
{
  InputParameters params = SinglePhaseFluidProperties::validParams();
  params.addClassDescription(
      "Water and steam properties using the 1967 IFC formulation implemented by TOUGH");
  return params;
}

ImpresKinWaterIFC67FluidProperties::ImpresKinWaterIFC67FluidProperties(
    const InputParameters & parameters)
  : SinglePhaseFluidProperties(parameters)
{
}

std::string
ImpresKinWaterIFC67FluidProperties::fluidName() const
{
  return "water";
}

Real
ImpresKinWaterIFC67FluidProperties::molarMass() const
{
  return molar_mass;
}

Real
ImpresKinWaterIFC67FluidProperties::criticalPressure() const
{
  return critical_pressure;
}

Real
ImpresKinWaterIFC67FluidProperties::criticalTemperature() const
{
  return critical_temperature;
}

Real
ImpresKinWaterIFC67FluidProperties::criticalDensity() const
{
  return 1.0 / critical_volume;
}

Real
ImpresKinWaterIFC67FluidProperties::triplePointPressure() const
{
  return saturationPressure(minimum_temperature);
}

Real
ImpresKinWaterIFC67FluidProperties::triplePointTemperature() const
{
  return minimum_temperature;
}

void
ImpresKinWaterIFC67FluidProperties::checkPressureTemperature(Real pressure, Real temperature) const
{
  if (pressure <= 0.0 || pressure > maximum_pressure)
    mooseError(name(),
               ": pressure ",
               pressure,
               " Pa is outside the IFC-67 range 0 < p <= ",
               maximum_pressure,
               " Pa");
  if (temperature < minimum_temperature || temperature > maximum_temperature)
    mooseError(name(),
               ": temperature ",
               temperature,
               " K is outside the IFC-67 range ",
               minimum_temperature,
               " <= T <= ",
               maximum_temperature,
               " K");
}

bool
ImpresKinWaterIFC67FluidProperties::isLiquid(Real pressure, Real temperature) const
{
  return temperature <= liquid_maximum_temperature && pressure >= saturationPressure(temperature);
}

Real
ImpresKinWaterIFC67FluidProperties::rho_from_p_T(Real pressure, Real temperature) const
{
  checkPressureTemperature(pressure, temperature);
  return isLiquid(pressure, temperature) ? liquidState(pressure, temperature).density
                                         : vaporState(pressure, temperature).density;
}

void
ImpresKinWaterIFC67FluidProperties::rho_from_p_T(
    Real pressure, Real temperature, Real & rho, Real & drho_dp, Real & drho_dT) const
{
  checkPressureTemperature(pressure, temperature);
  const bool liquid = isLiquid(pressure, temperature);
  auto functor = [liquid](const auto & p, const auto & T)
  { return liquid ? liquidState(p, T).density : vaporState(p, T).density; };
  xyDerivatives(pressure, temperature, rho, drho_dp, drho_dT, functor);
}

Real
ImpresKinWaterIFC67FluidProperties::phaseEnthalpy(Real pressure,
                                                  Real temperature,
                                                  bool liquid) const
{
  return liquid ? liquidState(pressure, temperature).enthalpy
                : vaporState(pressure, temperature).enthalpy;
}

void
ImpresKinWaterIFC67FluidProperties::phaseEnthalpy(
    Real pressure, Real temperature, bool liquid, Real & enthalpy, Real & dh_dp, Real & dh_dT) const
{
  auto functor = [liquid](const auto & p, const auto & T)
  { return liquid ? liquidState(p, T).enthalpy : vaporState(p, T).enthalpy; };
  xyDerivatives(pressure, temperature, enthalpy, dh_dp, dh_dT, functor);
}

Real
ImpresKinWaterIFC67FluidProperties::h_from_p_T(Real pressure, Real temperature) const
{
  checkPressureTemperature(pressure, temperature);
  return phaseEnthalpy(pressure, temperature, isLiquid(pressure, temperature));
}

void
ImpresKinWaterIFC67FluidProperties::h_from_p_T(
    Real pressure, Real temperature, Real & h, Real & dh_dp, Real & dh_dT) const
{
  checkPressureTemperature(pressure, temperature);
  phaseEnthalpy(pressure, temperature, isLiquid(pressure, temperature), h, dh_dp, dh_dT);
}

Real
ImpresKinWaterIFC67FluidProperties::e_from_p_T(Real pressure, Real temperature) const
{
  const Real rho = rho_from_p_T(pressure, temperature);
  return h_from_p_T(pressure, temperature) - pressure / rho;
}

void
ImpresKinWaterIFC67FluidProperties::e_from_p_T(
    Real pressure, Real temperature, Real & e, Real & de_dp, Real & de_dT) const
{
  Real rho;
  Real drho_dp;
  Real drho_dT;
  rho_from_p_T(pressure, temperature, rho, drho_dp, drho_dT);

  Real h;
  Real dh_dp;
  Real dh_dT;
  h_from_p_T(pressure, temperature, h, dh_dp, dh_dT);

  e = h - pressure / rho;
  de_dp = dh_dp - 1.0 / rho + pressure * drho_dp / (rho * rho);
  de_dT = dh_dT + pressure * drho_dT / (rho * rho);
}

Real
ImpresKinWaterIFC67FluidProperties::mu_from_p_T(Real pressure, Real temperature) const
{
  return viscosity(rho_from_p_T(pressure, temperature), temperature);
}

void
ImpresKinWaterIFC67FluidProperties::mu_from_p_T(
    Real pressure, Real temperature, Real & mu, Real & dmu_dp, Real & dmu_dT) const
{
  checkPressureTemperature(pressure, temperature);
  const bool liquid = isLiquid(pressure, temperature);
  auto functor = [liquid](const auto & p, const auto & T)
  {
    const auto density = liquid ? liquidState(p, T).density : vaporState(p, T).density;
    return viscosity(density, T);
  };
  xyDerivatives(pressure, temperature, mu, dmu_dp, dmu_dT, functor);
}

Real
ImpresKinWaterIFC67FluidProperties::mu_from_rho_T(Real density, Real temperature) const
{
  return viscosity(density, temperature);
}

void
ImpresKinWaterIFC67FluidProperties::mu_from_rho_T(
    Real density, Real temperature, Real & mu, Real & dmu_drho, Real & dmu_dT) const
{
  auto functor = [](const auto & rho, const auto & T) { return viscosity(rho, T); };
  xyDerivatives(density, temperature, mu, dmu_drho, dmu_dT, functor);
}

Real
ImpresKinWaterIFC67FluidProperties::cp_from_p_T(Real pressure, Real temperature) const
{
  Real h;
  Real dh_dp;
  Real dh_dT;
  h_from_p_T(pressure, temperature, h, dh_dp, dh_dT);
  return dh_dT;
}

void
ImpresKinWaterIFC67FluidProperties::cp_from_p_T(
    Real pressure, Real temperature, Real & cp, Real & dcp_dp, Real & dcp_dT) const
{
  checkPressureTemperature(pressure, temperature);
  const bool liquid = isLiquid(pressure, temperature);
  auto cp_at = [this, liquid](Real p, Real T)
  {
    Real h;
    Real dh_dp;
    Real dh_dT;
    phaseEnthalpy(p, T, liquid, h, dh_dp, dh_dT);
    return dh_dT;
  };

  cp = cp_at(pressure, temperature);
  const Real dp = std::max(1.0, pressure * 1.0e-5);
  const Real dT = temperature * 1.0e-5;
  const Real p_lower = std::max(0.5 * pressure, pressure - dp);
  const Real p_upper = std::min(maximum_pressure, pressure + dp);
  const Real T_lower = std::max(minimum_temperature, temperature - dT);
  const Real T_upper = std::min(maximum_temperature, temperature + dT);
  dcp_dp = (cp_at(p_upper, temperature) - cp_at(p_lower, temperature)) / (p_upper - p_lower);
  dcp_dT = (cp_at(pressure, T_upper) - cp_at(pressure, T_lower)) / (T_upper - T_lower);
}

Real
ImpresKinWaterIFC67FluidProperties::vaporPressure(Real temperature) const
{
  Real psat;
  Real dpsat_dT;
  vaporPressure(temperature, psat, dpsat_dT);
  return psat;
}

void
ImpresKinWaterIFC67FluidProperties::vaporPressure(Real temperature,
                                                  Real & psat,
                                                  Real & dpsat_dT) const
{
  if (temperature < minimum_temperature || temperature > liquid_maximum_temperature)
    mooseError(name(),
               ": saturation temperature ",
               temperature,
               " K is outside the IFC-67 subregion 6 range ",
               minimum_temperature,
               " <= T <= ",
               liquid_maximum_temperature,
               " K");

  auto functor = [](const auto & T) { return saturationPressure(T); };
  typedef MetaPhysicL::DualNumber<Real, MetaPhysicL::NumberArray<1, Real>> Dual;
  Dual dual_temperature(temperature);
  dual_temperature.derivatives()[0] = 1.0;
  const Dual dual_pressure = functor(dual_temperature);
  psat = dual_pressure.value();
  dpsat_dT = dual_pressure.derivatives()[0];
}

Real
ImpresKinWaterIFC67FluidProperties::vaporTemperature(Real pressure) const
{
  Real Tsat;
  Real dTsat_dp;
  vaporTemperature(pressure, Tsat, dTsat_dp);
  return Tsat;
}

void
ImpresKinWaterIFC67FluidProperties::vaporTemperature(Real pressure,
                                                     Real & Tsat,
                                                     Real & dTsat_dp) const
{
  const Real minimum_saturation_pressure = saturationPressure(minimum_temperature);
  const Real maximum_saturation_pressure = saturationPressure(liquid_maximum_temperature);
  if (pressure < minimum_saturation_pressure || pressure > maximum_saturation_pressure)
    mooseError(name(),
               ": saturation pressure ",
               pressure,
               " Pa is outside the IFC-67 subregion 6 range ",
               minimum_saturation_pressure,
               " <= p <= ",
               maximum_saturation_pressure,
               " Pa");

  Real lower = minimum_temperature;
  Real upper = liquid_maximum_temperature;
  Tsat = 0.5 * (lower + upper);
  Real psat = 0.0;
  Real dpsat_dT = 0.0;
  for (const auto iteration : libMesh::make_range(50))
  {
    vaporPressure(Tsat, psat, dpsat_dT);
    const Real residual = psat - pressure;
    if (std::abs(residual) <= 1.0e-12 * pressure)
      break;

    if (residual < 0.0)
      lower = Tsat;
    else
      upper = Tsat;

    const Real newton_temperature = Tsat - residual / dpsat_dT;
    Tsat = newton_temperature > lower && newton_temperature < upper ? newton_temperature
                                                                    : 0.5 * (lower + upper);

    if (iteration == 49)
      mooseError(
          name(), ": IFC-67 saturation-temperature inversion failed at p = ", pressure, " Pa");
  }
  dTsat_dp = 1.0 / dpsat_dT;
}

Real
ImpresKinWaterIFC67FluidProperties::temperatureFromPH(Real pressure,
                                                      Real enthalpy,
                                                      bool & liquid,
                                                      bool & on_saturation_curve) const
{
  if (pressure <= 0.0 || pressure > maximum_pressure)
    mooseError(name(), ": pressure ", pressure, " Pa is outside the IFC-67 range");

  const Real p_sat_min = saturationPressure(minimum_temperature);
  const Real p_sat_max = saturationPressure(liquid_maximum_temperature);

  Real transition_temperature;
  if (pressure < p_sat_min)
  {
    liquid = false;
    on_saturation_curve = false;
    transition_temperature = minimum_temperature;
  }
  else
  {
    transition_temperature =
        pressure <= p_sat_max ? vaporTemperature(pressure) : liquid_maximum_temperature;
    const Real liquid_enthalpy = phaseEnthalpy(pressure, transition_temperature, true);
    const Real vapor_enthalpy = phaseEnthalpy(pressure, transition_temperature, false);

    if (pressure <= p_sat_max && enthalpy >= liquid_enthalpy && enthalpy <= vapor_enthalpy)
    {
      liquid = false;
      on_saturation_curve = true;
      return transition_temperature;
    }

    if (pressure > p_sat_max && enthalpy >= liquid_enthalpy && enthalpy <= vapor_enthalpy)
      mooseError(name(),
                 ": enthalpy ",
                 enthalpy,
                 " J/kg lies in the unsupported IFC-67 region between subregions 1 and 2 at p = ",
                 pressure,
                 " Pa");

    liquid = enthalpy < liquid_enthalpy;
    on_saturation_curve = false;
  }

  Real lower = liquid ? minimum_temperature : transition_temperature;
  Real upper = liquid ? transition_temperature : maximum_temperature;
  Real temperature = 0.5 * (lower + upper);

  for (const auto iteration : libMesh::make_range(80))
  {
    Real calculated_enthalpy;
    Real dh_dp;
    Real dh_dT;
    phaseEnthalpy(pressure, temperature, liquid, calculated_enthalpy, dh_dp, dh_dT);
    const Real residual = calculated_enthalpy - enthalpy;
    if (std::abs(residual) <= 1.0e-10 * std::max(1.0, std::abs(enthalpy)))
      return temperature;

    if (residual < 0.0)
      lower = temperature;
    else
      upper = temperature;

    const Real newton_temperature = temperature - residual / dh_dT;
    temperature = newton_temperature > lower && newton_temperature < upper ? newton_temperature
                                                                           : 0.5 * (lower + upper);

    if (iteration == 79)
      mooseError(name(),
                 ": IFC-67 T(p,h) inversion failed at p = ",
                 pressure,
                 " Pa and h = ",
                 enthalpy,
                 " J/kg");
  }

  return temperature;
}

Real
ImpresKinWaterIFC67FluidProperties::T_from_p_h(Real pressure, Real enthalpy) const
{
  bool liquid;
  bool on_saturation_curve;
  return temperatureFromPH(pressure, enthalpy, liquid, on_saturation_curve);
}

void
ImpresKinWaterIFC67FluidProperties::T_from_p_h(
    Real pressure, Real enthalpy, Real & T, Real & dT_dp, Real & dT_dh) const
{
  bool liquid;
  bool on_saturation_curve;
  T = temperatureFromPH(pressure, enthalpy, liquid, on_saturation_curve);

  if (on_saturation_curve)
  {
    Real unused_temperature;
    vaporTemperature(pressure, unused_temperature, dT_dp);
    dT_dh = 0.0;
    return;
  }

  Real calculated_enthalpy;
  Real dh_dp;
  Real dh_dT;
  phaseEnthalpy(pressure, T, liquid, calculated_enthalpy, dh_dp, dh_dT);
  dT_dp = -dh_dp / dh_dT;
  dT_dh = 1.0 / dh_dT;
}
