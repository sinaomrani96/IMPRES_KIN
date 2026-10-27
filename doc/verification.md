# Verification: 27 October 2026

Built on Linux/WSL2 with the MOOSE Conda environment pinned in `environment.yml`.
MOOSE revision: `b709c872b224974c3d032a14c6b7d4ca46db9f33`
(`cpgr/moose`, `brineco2-halite-precipitation`). The public branch was checked and
points to this revision.

| Check | Result |
| --- | --- |
| Standard application build, `make -j2` | Passed |
| Clean dependency build and application recompilation | Passed |
| Regression harness, `./run_tests -j2` | 35 passed, 0 skipped, 0 failed |
| Unit build, `make -C unit -j2` | Passed |
| Unit executable, `./unit/run_tests` | 30 passed |
| Research inputs, `--check-input` | 120 of 120 passed |
| C++ formatting, `clang-format --dry-run --Werror` | Passed |
| Staged source whitespace, `git diff --cached --check` | Passed |
| Dependency linkage | Clean PorousFlow/FluidProperties libraries, no missing libraries |

The clean dependency check extracted the committed PorousFlow and FluidProperties
sources without any untracked objects or working-tree patches. Those two modules
were rebuilt separately, and the application was recompiled against their headers
and libraries. The unaffected framework and other module dependencies reused their
existing builds. The regression and unit suites were then run against these clean
libraries. The original MOOSE source tree was retained.

Coverage includes Jacobians, evaporation activation thresholds and capacity limits,
salt precipitation/dissolution conservation, IFC-67 water properties, BrineCO2
thermodynamics, disabled cross-phase partitioning, and swapped phase indices.
The added phase-index test checks both gas saturation and its composition derivative.
All 71 custom registered runtime types belong to `ImpresKinApp`.

One research overlay repeated an inactive-gas kernel already defined by its included
base input; the duplicate was removed without changing the base model. The only
failed initial syntax check then passed.

Input checking verifies syntax, referenced objects, and setup. It does not establish
transient convergence or physical validity for every research example. The large
research studies were not all run to their final simulation times.
