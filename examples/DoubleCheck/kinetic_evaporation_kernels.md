# Kinetic water-evaporation kernels

This PorousFlow tree provides six one-way kinetic evaporation kernels. They
transfer water only while the gas water mass fraction is below a fixed or
EOS-computed equilibrium value. None of them models condensation.

For every model, define the vapour deficit

    D = max(Y_H2O_eq - Y_H2O_gas, 0).

Use the chosen kernel twice with identical physical parameters:

1. source_sign = 1 on the gas-water equation;
2. source_sign = -1 on the liquid-water equation.

Using only one term, or using different parameters in the pair, does not
conserve total water.

## 1. ImpresKinKineticWaterEvaporation

    E = phi_old * S_liq * rho_liq * k * D * f_gas * f_CO2

The gas and CO2 factors increase linearly above minimum_gas_saturation and
minimum_gas_co2_mass_fraction. This version uses old porosity. In the
DoubleCheck component layout, explicitly set water_component = 0 and
co2_component = 3; the class default for co2_component is 2.

## 2. ImpresKinKineticWaterEvaporationCurrentPorosity

This uses the same rate and gas/CO2 factors as the base kernel, but replaces
old porosity with current porosity and includes its PorousFlow-variable
derivatives in the Jacobian. Use it when halite changes porosity.

## 3. ImpresKinKineticWaterEvaporationSaturationThreshold

    E = phi_old * S_liq * rho_liq * k * D * a_g(S_gas)

The cubic activity a_g is zero below minimum_gas_saturation, changes smoothly
to one over gas_saturation_transition_width, and remains one above the
transition. There is no CO2-presence factor. The smooth switch is generally
easier for Newton solves than a hard phase-appearance switch.

## 4. ImpresKinKineticWaterEvaporationThresholdCurrentPorosity

    E = phi * S_liq * rho_liq * k * D, if S_gas > S_gas_min
    E = 0,                             otherwise

This uses current porosity and a strict gas-saturation switch. It has no
CO2-presence factor. The discontinuity can cause timestep cuts when gas first
appears.

## 5. ImpresKinKineticWaterEvaporationGasCapacity

    E = phi * S_gas * rho_gas * k * D * a_g(S_gas) * a_l(S_liq)

This scales transfer with gas storage instead of liquid storage. Gas and
liquid availability use smooth cubic transitions. Away from the transitions,
k is the inverse relaxation time of the gas water fraction. This is also the
only variant whose Jacobian includes pressure, temperature, and salinity
derivatives of an EOS-computed equilibrium water fraction.

This is usually the clearest choice when injected gas creates the gas phase
and k represents a gas-humidity relaxation rate.

## 6. ImpresKinKineticWaterEvaporationGasSwitch

This uses current porosity, liquid storage, and the hard condition
S_gas > minimum_gas_saturation. Its physical rate is effectively the same as
ImpresKinKineticWaterEvaporationThresholdCurrentPorosity, but its interface
does not expose unused CO2-presence parameters.

## Equilibrium options

Use either a fixed limit:

    gas_water_mass_fraction_limit = 0.0021

or the Brine-CO2 equation of state:

    fluid_state = fs
    xnacl = xsalt
    temperature_unit = Celsius

When fluid_state is supplied, it takes precedence over the fixed limit.

## DoubleCheck component convention

Indices are zero based.

| Component | Liquid phase 0 | Gas phase 1 |
|---|---|---|
| 0 | zero | water vapour, yh2o |
| 1 | dissolved salt, xsalt | zero |
| 2 | liquid water, 1 - xsalt | zero |
| 3 | dissolved CO2 (zero here) | CO2, 1 - yh2o |

Thus all variants use water_component = 0. The base and current-porosity
variants additionally require co2_component = 3.

See kinetic_evaporation_variants.i for a selectable example containing a
conservative source/sink pair for every variant.
