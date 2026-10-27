# IMPRES_KIN

IMPRES_KIN is a MOOSE application for kinetic and equilibrium salt precipitation,
water evaporation, and porosity/permeability feedback in porous media. It enables
`POROUS_FLOW := yes`; MOOSE supplies PorousFlow and its transitive module dependencies.
Only application-specific extensions live in this repository.

## Build and test

Install the MOOSE development environment following the
[MOOSE installation guide](https://mooseframework.inl.gov/getting_started/installation/conda.html).
The migration was built with Linux/WSL2, `moose-dev=2026.06.16=mpich`, and the
MOOSE revision in [`MOOSE_REVISION`](MOOSE_REVISION).

This first release uses the halite-precipitation branch of
[`cpgr/moose`](https://github.com/cpgr/moose/tree/brineco2-halite-precipitation).
It provides equilibrium halite state/porosity interfaces used by the existing models.
The pinned revision is required for a reproducible build; compatibility with other
MOOSE revisions must be checked before upgrading.

```bash
mkdir -p ~/projects
cd ~/projects
git clone https://github.com/sinaomrani96/IMPRES_KIN.git
cd IMPRES_KIN
# Create this environment once, then activate it for each session.
conda env create -f environment.yml
conda activate moose
# Creates a sibling ../moose checkout; refuses to overwrite an existing directory.
./scripts/checkout_moose.sh
make -j2
./run_tests -j2
make -C unit -j2
./unit/run_tests
```

For an existing compatible MOOSE checkout, skip `checkout_moose.sh` and set
`export MOOSE_DIR=/absolute/path/to/moose`. The Makefile also recognizes a checkout
inside `IMPRES_KIN/moose`. Use the same `MOOSE_DIR` for builds and tests.
Two parallel compile jobs are suitable for the original 8 GB development machine;
increase the count according to available memory.

## Run

```bash
./impres_kin-opt -i test/tests/kinetic_water_evaporation_current_porosity/current_porosity_jacobian.i
```

Use `./impres_kin-opt --help` for command-line options and
`./impres_kin-opt --dump` to inspect the registered object syntax.
[`examples/`](examples) contains the migrated research inputs, including
`salt_evaporation_case.i`, AD/FV variants, and diagnostic studies. These are research
cases with different model choices and costs; the automated verification set is
under [`test/tests/`](test/tests), with property/fluid-state tests under [`unit/`](unit).
Examples are retained for development and are not all validated benchmarks.

## Naming and development

The C++ application is `ImpresKinApp`; the executable is `impres_kin-opt`.
Custom objects use `ImpresKin...`, `ADImpresKin...`, and `FVImpresKin...` names.
For example, the former `PorousFlowKineticSaltPrecipitation` is now
`ImpresKinKineticSaltPrecipitation`. Generic `My...` names were replaced with
names describing their function. Standard MOOSE object names and `PorousFlow_*`
material property names retain their framework names.

See [`doc/migration/class_names.json`](doc/migration/class_names.json) for the
complete rename map, [`doc/migration/README.md`](doc/migration/README.md) for migration
notes, and [`CONTRIBUTING.md`](CONTRIBUTING.md) for the development workflow.
The original LGPL 2.1 license and upstream attribution are preserved.
