
[Mesh]
  type = GeneratedMesh
  dim = 2
  nx = 200
  ny = 1
  xmin = 0.15 # wellbore radius (m)
  xmax = 60000 # reservoir outer radius (m)
  ymin = 0
  ymax = 10
  bias_x = 1.06 # 0.10 m first cell; geometric growth away from the well
  coord_type = RZ
  rz_coord_axis = Y
[]

# [Debug]
#   show_material_props = true
# []

[Problem]
  type = FEProblem
[]

[GlobalParams]
  PorousFlowDictator = dictator
  gravity = '0 0 0'
[]

[Variables]
  [pgas]
    initial_condition = 12e6 # 12 MPa
  []
  [zi]
    initial_condition = 0 # total CO2 mass fraction (no CO2 initially)
    scaling = 1e8
  []
  [xnacl]
    initial_condition = 0.15 # 15 wt% initial salinity; well below the 0.2672
    # solubility limit so that cells must be substantially dried out before halite
    # forms, letting the dry-out front develop a finite width and propagate
    # radially rather than instantly clogging the wellbore cell
  []
[]

[AuxVariables]
  # --- diagnostics ---
  [halite]
    order = CONSTANT
    family = MONOMIAL
  []
  [porosity]
    order = CONSTANT
    family = MONOMIAL
  []
  [permeability]
    order = CONSTANT
    family = MONOMIAL
  []
  [saturation_gas]
    order = CONSTANT
    family = MONOMIAL
  []
  [x1] # dissolved CO2 mass fraction in liquid
    order = CONSTANT
    family = MONOMIAL
  []
  [darcy_x]
    order = CONSTANT
    family = MONOMIAL
  []
  [darcy_y]
    order = CONSTANT
    family = MONOMIAL
  []
  [press_liq]
    order = CONSTANT
    family = MONOMIAL
  []
  [y_h2o]
    order = CONSTANT
    family = MONOMIAL
  []
[]

[Kernels]
  # Fluid component 0 (H2O)
  [mass0]
    type = PorousFlowMassTimeDerivative
    fluid_component = 0
    variable = pgas
  []
  [flux0]
    type = PorousFlowAdvectiveFlux
    fluid_component = 0
    variable = pgas
  []
  # Fluid component 1 (CO2)
  [mass1]
    type = PorousFlowMassTimeDerivative
    fluid_component = 1
    variable = zi
  []
  [flux1]
    type = PorousFlowAdvectiveFlux
    fluid_component = 1
    variable = zi
  []
  # Fluid component 2 (NaCl) - conserved, with a precipitation sink
  [mass2]
    type = PorousFlowMassTimeDerivative
    fluid_component = 2
    variable = xnacl
  []
  [flux2]
    type = PorousFlowAdvectiveFlux
    fluid_component = 2
    variable = xnacl
  []
  [salt_precipitation]
    # Removes the precipitated salt mass d/dt(rho_halite * c_halite) from the
    # brine balance; the same conserved salt either stays dissolved or becomes
    # solid halite, so the scheme is exactly mass conservative.
    type = PorousFlowPrecipitateMassTimeDerivative
    variable = xnacl
  []
[]

[AuxKernels]
  [halite]
    type = MaterialRealAux
    variable = halite
    property = PorousFlow_halite_volume_fraction_nodal
    execute_on = 'timestep_end'
  []
  [porosity]
    type = PorousFlowPropertyAux
    variable = porosity
    property = porosity
    execute_on = 'timestep_end'
  []
  [permeability]
    type = PorousFlowPropertyAux
    variable = permeability
    property = permeability
    row = 0
    column = 0
    execute_on = 'timestep_end'
  []
  [saturation_gas]
    type = PorousFlowPropertyAux
    variable = saturation_gas
    property = saturation
    phase = 1
    execute_on = 'timestep_end'
  []
  [press_liq]
    type = PorousFlowPropertyAux
    variable = press_liq
    property = pressure
    phase = 0
    execute_on = 'timestep_end'
  []
  [x1]
    type = PorousFlowPropertyAux
    variable = x1
    property = mass_fraction
    phase = 0
    fluid_component = 1
    execute_on = 'timestep_end'
  []
  [y_h2o]
    type = PorousFlowPropertyAux
    variable = y_h2o
    property = mass_fraction
    phase = 1
    fluid_component = 0
    execute_on = 'timestep_end'
  []
  [darcy_x]
    type = PorousFlowDarcyVelocityComponent
    variable = darcy_x
    component = x
  []
  [darcy_y]
    type = PorousFlowDarcyVelocityComponent
    variable = darcy_y
    component = y
  []
[]

[UserObjects]
  [dictator]
    type = PorousFlowDictator
    porous_flow_vars = 'pgas zi xnacl'
    number_fluid_phases = 2
    number_fluid_components = 3
  []
  [pc]
    type = PorousFlowCapillaryPressureBC
    pe = 1e3
    lambda = 0.7
    pc_max = 1e6
  []
  [fs]
    type = ImpresKinBrineCO2
    brine_fp = brine
    co2_fp = co2
    capillary_pressure = pc
    salt_component = 2 # xnacl is the conserved total-salt component
    precipitate_salt = true # enable local-equilibrium halite precipitation
  []
  [pctmp]
    # Constant capillary pressure fed ONLY to the [brineco2] PorousFlowFluidState
    # material (NOT to the fluid-state UO fs, which keeps the VG pc above).  This
    # zeroes dpc/dS in the material so the steep VG capillary derivative does not
    # enter the SMP analytic Jacobian / liquid-flux linearisation near dry-out -
    # the key to clean NEWTON+SMP convergence.  See the header "Robustness" note.
    type = PorousFlowCapillaryPressureConst
    pc = 0
  []
  [pls_total_outflow_mass]
    type = PorousFlowSumQuantity
  []
  [pls1_total_outflow_mass]
    type = PorousFlowSumQuantity
  []
  [pls2_total_outflow_mass]
    type = PorousFlowSumQuantity
  []
[]

[FluidProperties]
  [co2sw]
    type = CO2FluidProperties
  []
  [co2]
    type = TabulatedBicubicFluidProperties
    input_fp = co2sw
    pressure_min = 1e4
    pressure_max = 5e7
    num_p = 300
  []
  [water]
    type = Water97FluidProperties
  []
  [watertab]
    type = TabulatedBicubicFluidProperties
    input_fp = water
    temperature_min = 273.15
    temperature_max = 573.15
    pressure_min = 1e4
    pressure_max = 5e7
    num_p = 300
    fluid_property_output_file = water_fluid_properties.csv
  []
  [brine]
    type = BrineFluidProperties
    water_fp = watertab
  []
[]

[Materials]
  [temperature]
    type = PorousFlowTemperature
    temperature = 50
    block = 0
  []
  [brineco2]
    type = PorousFlowFluidState
    gas_porepressure = pgas
    z = zi
    temperature_unit = Celsius
    xnacl = xnacl
    capillary_pressure = pctmp # const pc: zeroes dpc/dS for SMP - see header & [pctmp]
    fluid_state = fs
    block = 0
  []

  # --- native local-equilibrium halite: solid volume fraction from the flash ---
  [halite]
    # Converts the precipitated-salt mass fraction reported by the BrineCO2 flash
    # into a solid halite volume fraction c_halite (m3 halite / m3 rock).
    type = PorousFlowHaliteVolumeFraction
    block = 0
  []

  # --- feedback: halite volume fraction reduces porosity, then permeability ---
  [porosity]
    type = PorousFlowPorosity
    porosity_zero = 0.12
    chemical_equilibrium = true # subtract the equilibrium halite volume fraction
    # Floor porosity at a small positive value so it cannot go negative once the
    # pore space is filled by precipitated halite.  Kozeny-Carman then chokes the
    # permeability toward its floor, throttling inflow and self-limiting further
    # precipitation (the physical dry-out shutdown).
    porosity_min = 1e-4
    block = 0
  []
  # [permeability]
  #   type = PorousFlowPermeabilityKozenyCarman
  #   poroperm_function = kozeny_carman_phi0
  #   phi0 = 0.12
  #   n = 2
  #   m = 2
  #   k0 = 1e-13
  #   k_anisotropy = '1 0 0 0 0.1 0 0 0 1'
  #   block = 0
  # []
  [permeability]
    type = ImpresKinPermeabilityKozenyCarmanPorosityZero
    porosity_zero = 0.12
    A = 1e-13
    m = 3
    k_anisotropy = '1 0 0  0 0.1 0  0 0 1'
    block = 0
  []
  [relperm_water]
    type = PorousFlowRelativePermeabilityBC
    phase = 0
    s_res = 0.23
    sum_s_res = 0.23
    lambda = 1.2
  []
  [relperm_gas]
    type = PorousFlowRelativePermeabilityBC
    phase = 1
    s_res = 0.0
    sum_s_res = 0.23
    nw_phase = true
    lambda = 2
  []
  # [relperm_water]
  #   type = PorousFlowRelativePermeabilityVG
  #   m = 0.457
  #   phase = 0
  #   s_res = 0.3
  #   sum_s_res = 0.35
  #   block = 0
  # []
  # [relperm_gas]
  #   type = PorousFlowRelativePermeabilityCorey
  #   n = 2
  #   phase = 1
  #   s_res = 0.05
  #   sum_s_res = 0.35
  #   block = 0
  # []
[]

# [BCs]
#   # # Far-field: hold reservoir pressure by letting fluid escape at the outer radius
#   # # Far-field: hold reservoir pressure with a simple Dirichlet BC (as in
#   # # theis_brineco2.i).  A mobility-based PorousFlowSink would pull
#   # # permeability -> (chemical) porosity -> the precipitation chemistry onto this
#   # # boundary; evaluating those nodal materials on a 1D boundary face trips a
#   # # latent out-of-bounds in PorousFlowMaterial::computeNodalProperties (asserts
#   # # in a devel build).  The Dirichlet BC avoids that dependency entirely, and the
#   # # outer boundary is far from the near-well dry-out so the BC type is immaterial.
#   # [right_pressure]
#   #   type = DirichletBC
#   #   boundary = right
#   #   variable = pgas
#   #   value = 12e6
#   # []
#   # # Inject CO2 (component 1) as a prescribed mass flux distributed over the
#   # # wellbore boundary.  A flux BC is gentler on the solver than a point source
#   # # into the tiny innermost cell.  Negative flux_function = injection (a
#   # # PorousFlowSink residual is positive for removal).
#   # # [inject_co2]
#   # #   type = PorousFlowSink
#   # #   boundary = left
#   # #   variable = zi
#   # #   flux_function = injection_rate
#   # # []
#   # [right_gas_component2]
#   #   type = PorousFlowOutflowBC
#   #   boundary = right
#   #   variable = zi
#   #   mass_fraction_component = 1
#   # []
#   # [right_gas_component2]
#   #   type = PorousFlowOutflowBC
#   #   boundary = right
#   #   variable = zi
#   #   mass_fraction_component = 1
#   # []
#   # [salt_out]
#   #   type = PorousFlowPiecewiseLinearSink
#   #   boundary = right
#   #   variable = xnacl
#   #   multipliers = '0 1e9'
#   #   pt_vals = '0 1e9'
#   #   fluid_phase = 0
#   #   flux_function = 100
#   #   # use_mobility = true
#   #   # use_relperm = true
#   #   mass_fraction_component = 2
#   # []
#   # [inject_co2]
#   #   type = FunctionNeumannBC # Bypasses the PorousFlow material face loop
#   #   boundary = left
#   #   variable = zi
#   #   function = injection_rate
#   # []
#   [inject_co2]
#     type = PorousFlowSink # Bypasses the PorousFlow material face loop
#     boundary = left
#     variable = zi
#     flux_function = gasfunc
#   []
# []

# [Functions]
#   [injection_rate]
#     type = ParsedFunction
#     # positive => injection for FunctionNeumannBC (residual = -test*func)
#     expression = '(q_max / area) * 0.5 * (1.0 - tanh((p_well - p_lim) / p_scale))'
#     symbol_names = 'area          q_max p_lim p_scale p_well'
#     symbol_values = '0.62831853    0.05  18e6  1e6     p_well' # Hardcoded area value
#   []
#   [gasfunc]
#     type = PiecewiseConstant
#     x = '-10000  0     5032340425'
#     y = '0  -1.6e-3    0'
#     direction = LEFT_INCLUSIVE
#   []
# []

# [Functions]
#   [injection_rate]
#     type = ParsedFunction
#     # Self-limiting CO2 injection: a target rate q_max (kg/s) spread over the
#     # wellbore area, smoothly ramped to zero as the well pressure p_well
#     # approaches the bottom-hole limit p_lim.  This models injectivity loss as
#     # the near-well rock clogs and keeps the pressure bounded (a fixed-flux well
#     # would otherwise run away once permeability chokes).  p_well is lagged (a
#     # postprocessor), which is fine for a soft limiter.
#     expression = '-(q_max / area) * 0.5 * (1.0 - tanh((p_well - p_lim) / p_scale))'
#     symbol_names = 'area          q_max p_lim p_scale p_well'
#     symbol_values = 'injection_area 0.02  18e6  1e6     p_well'
#   []
# []




[Postprocessors]
  [p_well]
    type = PointValue
    point = '60000 0 0'
    variable = pgas
    execute_on = 'initial timestep_begin' # lagged feedback for injection_rate
  []

[]

[DiracKernels]
  [pls]
    type = PorousFlowPolyLineSink
    fluid_phase = 1
    point_file = ex01.bh_lower
    variable = zi
    p_or_t_vals = '-1E9 1E9'
    fluxes = '-1.5e-2 -1.5e-2'
    # line_length = 10
    SumQuantityUO = pls_total_outflow_mass
    # variable = sat_gas
    # p_or_t_vals = '-1E9 1E9'
    # fluxes = '-1.5e-2 -1.5e-2'
    # line_base = '1 0.15 0'
    # line_direction = '0 1 0'
  []
  # [pls2]
  #   type = PorousFlowPolyLineSink
  #   fluid_phase = 1
  #   line_length = 10
  #   SumQuantityUO = pls2_total_outflow_mass
  #   variable = sat_gas
  #   p_or_t_vals = '-1E9 1E9'
  #   fluxes = '1 1'
  #   line_base = '1 60000 0'
  #   line_direction = '0 1 0'
  # []
[]


# [Controls]
#   [injection1]
#     type = ConditionalFunctionEnableControl
#     enable_objects = 'DiracKernels::pls'
#     # disable_objects = 'DiracKernels::pls1'
#     conditional_function = injection_schedule1
#   []
#   # [injection2]
#   #   type = ConditionalFunctionEnableControl
#   #   enable_objects = 'DiracKernels::pls1'
#   #   disable_objects = 'DiracKernels::pls'
#   #   conditional_function = injection_schedule2
#   # []
# []

[BCs]
  [remove_water]
    type = FunctionNeumannBC # Bypasses the PorousFlow material face loop
    boundary = right
    variable = pgas
    function = injection_rate
  []
  # [inj_co2]
  #   type = FunctionNeumannBC # Bypasses the PorousFlow material face loop
  #   boundary = left
  #   variable = sat_gas
  #   function = gasfunc
  # []
  # [remove_water]
  #   type = DirichletBC # Bypasses the PorousFlow material face loop
  #   boundary = right
  #   variable = pp_liq
  #   value = 12e6
  # []
  # [brine_out]
  #   type = PorousFlowPiecewiseLinearSink
  #   boundary = right
  #   variable = pp_liq
  #   multipliers = '0 1e9'
  #   pt_vals = '0 1e9'
  #   fluid_phase = 0
  #   flux_function = 1e-5
  #   # use_mobility = true
  #   # use_relperm = true
  #   mass_fraction_component = 2
  # []
  # [salt_out]
  #   type = PorousFlowPiecewiseLinearSink
  #   boundary = right
  #   variable = xsalt
  #   multipliers = '0 1e9'
  #   pt_vals = '0 1e9'
  #   fluid_phase = 0
  #   flux_function = 1e-3
  #   # use_mobility = true
  #   # use_relperm = true
  #   mass_fraction_component = 1
  # []
[]

[Functions]
  [injection_rate]
    type = ParsedFunction
    # positive => injection for FunctionNeumannBC (residual = -test*func)
    expression = '-(q_max / area) * 0.5 * (1.0 - tanh((p_lim - p_well ) / p_scale))'
    symbol_names = 'area          q_max p_lim p_scale p_well'
    symbol_values = '3769911.18    9e5  1.2e7  1e6     p_well' # Hardcoded area value
  []
  [gasfunc]
    type = PiecewiseConstant
    x = '-10000  0     6.3072e7'
    y = '0  +1.5e-3    0'
    direction = LEFT_INCLUSIVE
  []
    [injection_schedule1]
    type = ParsedFunction
    expression = 'if(t >= 0 & t <= 1e8, 1, 0)'
  []
    [injection_schedule2]
    type = ParsedFunction
    expression = 'if(t >= 1e6, 1, 0)'
  []
[]

[Preconditioning]
  active = preferred
  [mumps_is_best_for_parallel_jobs]
    type = SMP
    full = true
    petsc_options_iname = '-pc_type -sub_pc_factor_shift_type -pc_factor_mat_solver_package'
    petsc_options_value = ' lu   NONZERO    mumps'
  []
  [lu_mumps]
    type = SMP
    full = true
    petsc_options_iname = '-pc_type -pc_factor_mat_solver_package -pc_factor_shift_type -pc_factor_shift_amount'
    petsc_options_value = 'lu       mumps                         NONZERO               1e-10'
  []
  [basic]
    type = SMP
    full = true
    petsc_options_iname = '-ksp_type -pc_type -sub_pc_type -sub_pc_factor_shift_type -pc_asm_overlap -snes_type'
    petsc_options_value = 'gmres      asm      lu           NONZERO                   2            vinewtonssls'
  []
  [preferred]
        type = SMP
        full = true
        petsc_options_iname = '-pc_type -sub_pc_factor_shift_type -pc_factor_mat_solver_package -snes_type -pc_factor_shift_type -snes_linesearch_type'
        petsc_options_value = 'lu NONZERO mumps vinewtonssls nonzero l2'
  []
  [preferred1]
        type = SMP
        full = true
        petsc_options_iname = '-pc_type -sub_pc_factor_shift_type -pc_factor_mat_solver_package -snes_type -pc_factor_shift_type -snes_linesearch_type'
        petsc_options_value = 'lu NONZERO mumps vinewtonssls nonzero none'
  []
  [smp1]
    type = SMP
    full = true
    petsc_options_iname = '-ksp_type -pc_type -sub_pc_type -sub_pc_factor_shift_type'
    petsc_options_value = 'gmres bjacobi lu NONZERO'
  []
  [smp]
    # this block is part of what is being tested, see "tests" file
    type = SMP
    full = true
  []
[]


[Executioner]
  type = Transient
  solve_type = NEWTON
  end_time = 6.2208e+07
  nl_abs_tol = 1e-6
  nl_rel_tol = 1e-6
  nl_max_its = 30
  # automatic_scaling  = true
  # dtmax = 2.5e4
  # nl_max_its = 20
  l_max_its = 100
  # nl_abs_tol = 5e-6
  dtmax = 2.5e4 # cap on the step.  The local-equilibrium path is robust enough
  # line_search = basic
  [TimeStepper]
    type = IterationAdaptiveDT
    dt = 1
    growth_factor = 1.5 # native path takes the front without cutbacks
    cutback_factor = 0.5
  []
[]

[Outputs]
  print_linear_residuals = true
  perf_graph = true
  exodus = true
    [spatial]
    type = CSV
    sync_only = true
    # 0.5, 1, 2, 5, 10, 100 days - frames to watch the halite bank build up at the well
    # and then march radially outward as the dry-out front advances
    sync_times = '4.32e4 8.64e4 2.16e5 4.32e5 8.64e5 1.296e6 1.728e6 2.16e6 4.32e6 8.64e6 1.296e7 1.728e7 2.16e7 4.32e7 8.64e7 8.64e8'
  []
[]

[Debug]
  show_var_residual_norms = true
     # show_top_residuals = 2
     # show_execution_order = 'INITIAL TIMESTEP_BEGIN'
[]
