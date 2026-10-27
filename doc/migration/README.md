# Migration from local MOOSE modules

The original active MOOSE checkout was the authoritative source for C++
code and regression tests. Older exported research inputs absent from that checkout
were also retained. Source directories in MOOSE were not changed by this migration.
`files.json` records the source-to-destination mapping; `class_names.json` records
class and alias renames. Generated results, `.orig` backups, and duplicate copies
were excluded. Built-in PorousFlow, FluidProperties, and dependency objects remain
in MOOSE.

All custom registrations moved from `PorousFlowApp` / `FluidPropertiesApp` to
`ImpresKinApp`. Application-specific classes, filenames, includes, fixtures, and
input object references were renamed together. Framework material property names
were retained because they form the PorousFlow interface.

`ImpresKinBrineCO2` retains the existing halite-capable fluid-state implementation
and the local liquid phase-index correction. The upstream implementation's internal
methods are nonvirtual, so a small subclass cannot replace its saturation call.
This single fluid-state implementation is retained under an application-owned name
so users do not need to patch MOOSE. Default physical parameters retain the original
model. The local `noLiquidCO2` and `noWaterVapor` tests referred to missing options;
those options are implemented here, enabled by default. Saturation uses the equivalent
two-component lever rule `(Z-Xco2)/(Yco2-Xco2)` to avoid division by zero when CO2
dissolution is disabled.

The dependency revision is pinned to the original halite-capable `cpgr/moose`
branch. This migration does not claim compatibility with arbitrary MOOSE versions.
The research examples preserve earlier experimental model choices; see the
verification report for what was actually compiled and run.
