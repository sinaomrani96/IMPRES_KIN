# Contributing

Fork this repository and create a branch for your changes. Build against the pinned
MOOSE revision in `MOOSE_REVISION`, activate the matching MOOSE environment, and use
`make -j2`, `./run_tests -j2`, `make -C unit -j2`, and `./unit/run_tests` before opening
a pull request. Explain the physical model, units, assumptions, and validation in
the change description.

Put new objects in matching `include/<category>/` and `src/<category>/` directories.
Use an `ImpresKin` prefix (or `ADImpresKin` / `FVImpresKin`), and register runtime
objects to `ImpresKinApp`. Keep existing MOOSE functionality in its module instead
of copying it here. Add a focused conservation, property, or Jacobian regression
under `test/tests/` or `unit/` when changing numerical behavior.

Format edited C++ files with `clang-format -i` using this repository's
`.clang-format`. Simulation outputs, build products, and local dependency checkouts
must stay out of commits. Research inputs in `examples/` may be exploratory;
promote a small, verified case to the regression suite when adding supported behavior.
