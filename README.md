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

## Run

```bash
./impres_kin-opt -i test/tests/kinetic_water_evaporation_current_porosity/current_porosity_jacobian.i
```

Use `./impres_kin-opt --help` for command-line options and
`./impres_kin-opt --dump` to inspect the registered object syntax.


See [`doc/migration/class_names.json`](doc/migration/class_names.json) for the
complete rename map, [`doc/migration/README.md`](doc/migration/README.md) for migration
notes, and [`CONTRIBUTING.md`](CONTRIBUTING.md) for the development workflow.
The original LGPL 2.1 license and upstream attribution are preserved.
