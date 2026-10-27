# ImpresKinWaterIFC67FluidProperties

!syntax description /FluidProperties/ImpresKinWaterIFC67FluidProperties

`ImpresKinWaterIFC67FluidProperties` implements the 1967 IFC industrial formulation
[!citep](ifc1967) used by the TOUGH family of porous-media simulators. It is a
legacy-equation alternative to [Water97FluidProperties.md], which uses
IAPWS-IF97.

The implemented IFC-67 regions are:

- subregion 1 for compressed liquid water, up to 350 degrees C;
- subregion 2 for superheated steam; and
- subregion 6 for the saturation curve, from 0 to 350 degrees C.

Density, specific enthalpy, specific internal energy, isobaric specific heat,
and dynamic viscosity are available as functions of pressure and temperature.
Saturation pressure, saturation temperature, and temperature as a function of
pressure and specific enthalpy are also implemented. Analytic derivatives are
provided for use with automatic differentiation, except that derivatives of
isobaric specific heat are evaluated numerically.

The dense near-critical IFC-67 subregions 3 through 5 are not implemented.
Thermal conductivity, entropy, sound speed, and isochoric specific heat are
also not part of this object. Use `Water97FluidProperties` when those
properties or the near-critical region are required.

## Range of validity

- $0 < p \leq 100$ MPa
- $273.15 \leq T \leq 1073.15$ K
- saturation properties are limited to $273.15 \leq T \leq 623.15$ K

The legacy IFC-67 reducing constants are retained to reproduce TOUGH-style
results: $T_c = 647.3$ K, $p_c = 22.12$ MPa, and
$v_c = 0.00317$ m$^3$/kg.

## Example

!listing
[FluidProperties]
  [water]
    type = ImpresKinWaterIFC67FluidProperties
  []
[]

The object can be used as the `input_fp` of
[TabulatedBicubicFluidProperties.md]. Its default tabulated property set
(`density enthalpy internal_energy viscosity`) is fully supported.

!syntax parameters /FluidProperties/ImpresKinWaterIFC67FluidProperties

!syntax inputs /FluidProperties/ImpresKinWaterIFC67FluidProperties

!syntax children /FluidProperties/ImpresKinWaterIFC67FluidProperties

!bibtex bibliography
