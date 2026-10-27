[Mesh]
  type = GeneratedMesh
  dim = 2
  nx = 200
  ny = 20
  xmin = 0.15 # wellbore radius (m)
  xmax = 60000 # reservoir outer radius (m)
  ymin = 0
  ymax = 10
  bias_x = 1.06 # 0.10 m first cell; geometric growth away from the well
  coord_type = RZ
  rz_coord_axis = Y
[]


[GlobalParams]
  PorousFlowDictator = dictator
  gravity = '0 0 0'
  temperature_unit = Celsius
[]



[AuxVariables]
  [bounds_dummy]
    order = FIRST
    family = LAGRANGE
  []
  [massfrac_ph0_sp0]
    initial_condition = 0
  []
  [massfrac_ph0_sp1]
    initial_condition = 0
  []
  [massfrac_ph0_sp2]
    initial_condition = 1
  []
  [massfrac_ph1_sp0]
    initial_condition = 0
  []
  [massfrac_ph1_sp1]
    initial_condition = 1
  []
  [massfrac_ph1_sp2]
    initial_condition = 0
  []
  [pp_gas]
    family = MONOMIAL
    order = CONSTANT
  []
  [sat_liq]
    family = MONOMIAL
    order = CONSTANT
  []
  [sat_co2]
    family = MONOMIAL
    order = CONSTANT
  []

[]

[AuxKernels]
  [pp_gas]
    type = PorousFlowPropertyAux
    property = pressure
    phase = 1
    variable = pp_gas
    execute_on = 'initial timestep_end'
  []
  [sat_liq]
    type = PorousFlowPropertyAux
    property = saturation
    variable = sat_liq
    phase = 0
    execute_on = 'initial timestep_end'
  []
  [sat_co2]
    type = PorousFlowPropertyAux
    property = saturation
    variable = sat_co2
    phase = 1
    execute_on = 'initial timestep_end'
  []
[]



[Variables]
  [pp_liq]
    initial_condition = 12e6
  []
  [sat_gas]
    initial_condition = 0
  []
  [yh2o]
    initial_condition = 0
  []
  # [xsalt]
  #   initial_condition = 0.1
  # []
[]

[Bounds]
  [yh2o_upper_bound]
    type = ConstantBounds
    variable = bounds_dummy
    bounded_variable = yh2o
    bound_type = upper
    bound_value = 0.0022
  []
  [yh2o_lower_bound]
    type = ConstantBounds
    variable = bounds_dummy
    bounded_variable = yh2o
    bound_type = lower
    bound_value = 0
  []
[]

[Kernels]
  [mass0]
    type = PorousFlowMassTimeDerivative
    variable = pp_liq
    fluid_component = 2
  []
  [flux0]
    type = PorousFlowAdvectiveFlux
    variable = pp_liq
    fluid_component = 2
  []
  [mass1]
    type = PorousFlowMassTimeDerivative
    variable = sat_gas
    fluid_component = 1
  []
  [flux1]
    type = PorousFlowAdvectiveFlux
    variable = sat_gas
    fluid_component = 1
  []
  [mass3]
    type = PorousFlowMassTimeDerivative
    variable = yh2o
    fluid_component = 0
  []
  [flux3]
    type = PorousFlowAdvectiveFlux
    variable = yh2o
    fluid_component = 0
  []
  [evaporation]
    type = ImpresKinKineticWaterEvaporation
    variable = yh2o
    xnacl = 0
    rate_coefficient = 1e-3
    minimum_gas_saturation = 1e-12
    # fluid_state = fs
    gas_water_mass_fraction_limit = 0.0022
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    co2_component = 1
    temperature_unit = Celsius
  []
  [evaporation_liquid_water_sink]
    type = ImpresKinKineticWaterEvaporation
    variable = pp_liq
    xnacl = 0
    rate_coefficient = 1e-3
    minimum_gas_saturation = 1e-12
    # fluid_state = fs
    gas_water_mass_fraction_limit = 0.0022
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    co2_component = 1
    source_sign = -1
    temperature_unit = Celsius
  []
  # [mass2]
  #   type = PorousFlowMassTimeDerivative
  #   variable = xsalt
  #   fluid_component = 1
  # []
  # [flux2]
  #   type = PorousFlowAdvectiveFlux
  #   variable = xsalt
  #   fluid_component = 1
  # []
[]

[UserObjects]
  [dictator]
    type = PorousFlowDictator
    porous_flow_vars = 'pp_liq sat_gas yh2o'
    number_fluid_phases = 2
    number_fluid_components = 3
  []
  # [pc]
  #   type = PorousFlowCapillaryPressureConst
  #   pc = 0
  #   # sat_lr = 0.2
  # []
  [pc]
    type = PorousFlowCapillaryPressureBC
    pe = 1e3
    lambda = 0.7
    pc_max = 1e6
    sat_lr = 0.23
  []
  # [pc]
  #   type = PorousFlowCapillaryPressureBC
  #   lambda = 0.7
  #   pe = 1e4
  # []
  [fs]
    type = ImpresKinBrineCO2
    brine_fp = brine
    co2_fp = co2
    capillary_pressure = pc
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
    # Generates the tabulation each run (self-contained).  For faster iteration,
    # swap to: fluid_property_file = water_fluid_properties.csv  +
    #          allow_fp_and_tabulation = true   (reads the file produced below)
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
  []
  [ps]
    type = PorousFlow2PhasePS
    phase0_porepressure = pp_liq
    phase1_saturation = sat_gas
    capillary_pressure = pc
  []
  [massfrac]
    type = ImpresKinEvaporationMassFraction
    xnacl = 0
    yh2o = yh2o
    liquid_phase = 0
    gas_phase = 1
    salt_component = 0
    liquid_water_component = 2
    gas_water_component = 0
    liquid_co2_component = 1
    gas_co2_component = 1
  []
  # [massfrac]
  #   type = PorousFlowMassFraction
  #   mass_fraction_vars = 'massfrac_ph0_sp0 massfrac_ph0_sp1 yh2o massfrac_ph1_sp1'
  # []
  [brine]
    type = PorousFlowBrine
    compute_enthalpy = false
    compute_internal_energy = false
    xnacl = 0
    phase = 0
  []
  [co2]
    type = PorousFlowSingleComponentFluid
    compute_enthalpy = false
    compute_internal_energy = false
    fp = co2
    phase = 1
  []
  [porosity]
    type = PorousFlowPorosityConst
    porosity = 0.12
  []
  [permeability]
    type = PorousFlowPermeabilityConst
    permeability = '1e-13 0 0 0 1e-14 0 0 0 1e-13'
  []
  # [relperm0]
  #   type = PorousFlowRelativePermeabilityCorey
  #   n = 2
  #   phase = 0
  #   s_res = 0.2
  #   sum_s_res = 0.3
  # []
  # [relperm1]
  #   type = PorousFlowRelativePermeabilityCorey
  #   n = 3
  #   phase = 1
  #   s_res = 0.1
  #   sum_s_res = 0.3
  # []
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
[]


# [DiracKernels]
#   [source]
#     type = PorousFlowSquarePulsePointSource
#     variable = sat_gas
#     point = '0 2.2 0'
#     mass_flux = 0.0001
#   []
# []


# [BCs]
#   [right_gas_component2]
#     type = PorousFlowOutflowBC
#     boundary = right
#     variable = sat_gas
#     mass_fraction_component = 1
#   []
#   [brine_out]
#     type = PorousFlowPiecewiseLinearSink
#     boundary = right
#     variable = pp_liq
#     multipliers = '0 1e9'
#     pt_vals = '0 1e9'
#     fluid_phase = 0
#     flux_function = 1e-3
#     use_mobility = true
#     use_relperm = true
#     mass_fraction_component = 0
#   []
#   [salt_out]
#     type = PorousFlowPiecewiseLinearSink
#     boundary = right
#     variable = xsalt
#     multipliers = '0 1e9'
#     pt_vals = '0 1e9'
#     fluid_phase = 0
#     flux_function = 1e-3
#     use_mobility = true
#     use_relperm = true
#     mass_fraction_component = 1
#   []
#   # [pp_liq_r]
#   #   type = DirichletBC
#   #   boundary = right
#   #   variable = pp_liq
#   #   value = 20e6
#   # []
#   # [salt_out]
#   #   type = PorousFlowPiecewiseLinearSink
#   #   boundary = right
#   #   variable = xsalt
#   #   multipliers = '0 1e9'
#   #   pt_vals = '0 1e9'
#   #   fluid_phase = 0
#   #   flux_function = 1e-3
#   #   use_mobility = true
#   #   use_relperm = true
#   #   mass_fraction_component = 1
#   # []
# []


[BCs]
  # # Far-field: hold reservoir pressure by letting fluid escape at the outer radius
  # # Far-field: hold reservoir pressure with a simple Dirichlet BC (as in
  # # theis_brineco2.i).  A mobility-based PorousFlowSink would pull
  # # permeability -> (chemical) porosity -> the precipitation chemistry onto this
  # # boundary; evaluating those nodal materials on a 1D boundary face trips a
  # # latent out-of-bounds in PorousFlowMaterial::computeNodalProperties (asserts
  # # in a devel build).  The Dirichlet BC avoids that dependency entirely, and the
  # # outer boundary is far from the near-well dry-out so the BC type is immaterial.
  # [right_gas_component2]
  #   type = PorousFlowOutflowBC
  #   boundary = right
  #   variable = sat_gas
  #   mass_fraction_component = 1
  # []
  [brine_out]
    type = PorousFlowPiecewiseLinearSink
    boundary = right
    variable = pp_liq
    multipliers = '0 1e9'
    pt_vals = '0 1e9'
    fluid_phase = 0
    flux_function = 1e-9
    # use_mobility = true
    # use_relperm = true
    mass_fraction_component = 0
  []
  # # Inject CO2 (component 1) as a prescribed mass flux distributed over the
  # # wellbore boundary.  A flux BC is gentler on the solver than a point source
  # # into the tiny innermost cell.  Negative flux_function = injection (a
  # # PorousFlowSink residual is positive for removal).
  # # [inject_co2]
  # #   type = PorousFlowSink
  # #   boundary = left
  # #   variable = zi
  # #   flux_function = injection_rate
  # # []
  # [right_gas_component2]
  #   type = PorousFlowOutflowBC
  #   boundary = right
  #   variable = zi
  #   mass_fraction_component = 1
  # []
  # [right_gas_component2]
  #   type = PorousFlowOutflowBC
  #   boundary = right
  #   variable = pp_liq
  #   mass_fraction_component = 0
  # []
  # [pp_liq_r]
  #   type = DirichletBC
  #   boundary = right
  #   variable = pp_liq
  #   value = 12e6
  # []
  # [inject_co2]
  #   type = FunctionNeumannBC # Bypasses the PorousFlow material face loop
  #   boundary = left
  #   variable = zi
  #   function = injection_rate
  # []
  [inject_co2]
    type = PorousFlowSink # Bypasses the PorousFlow material face loop
    boundary = left
    variable = sat_gas
    flux_function = gasfunc
  []
[]

[Functions]
  # [injection_rate]
  #   type = ParsedFunction
  #   # positive => injection for FunctionNeumannBC (residual = -test*func)
  #   expression = '(q_max / area) * 0.5 * (1.0 - tanh((p_well - p_lim) / p_scale))'
  #   symbol_names = 'area          q_max p_lim p_scale p_well'
  #   symbol_values = '0.62831853    0.05  18e6  1e6     p_well' # Hardcoded area value
  # []
  [gasfunc]
    type = PiecewiseConstant
    x = '-10000  0     6.3072e7'
    y = '0  -1.6e-3    0'
    direction = LEFT_INCLUSIVE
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
    petsc_options_iname = '-ksp_type -pc_type -sub_pc_type -sub_pc_factor_shift_type -pc_asm_overlap'
    petsc_options_value = 'gmres      asm      lu           NONZERO                   2             '
  []
  [preferred]
        type = SMP
        full = true
        petsc_options_iname = '-pc_type -sub_pc_factor_shift_type -pc_factor_mat_solver_package -snes_type -pc_factor_shift_type -snes_linesearch_type'
        petsc_options_value = 'lu NONZERO mumps vinewtonssls nonzero basic'
  []
  [preferred1]
        type = SMP
        full = true
        petsc_options_iname = '-pc_type -sub_pc_factor_shift_type -pc_factor_mat_solver_package -snes_type -pc_factor_shift_type -snes_linesearch_type'
        petsc_options_value = 'lu NONZERO mumps fas nonzero l2'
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
  end_time = 6.3072e7

  nl_max_its = 20
  l_max_its = 100
  nl_abs_tol = 1e-6
  # dtmax = 2.5e4 # cap on the step.  The local-equilibrium path is robust enough
  # line_search = basic
  [TimeStepper]
    type = IterationAdaptiveDT
    dt = 1
    growth_factor = 1.5 # native path takes the front without cutbacks
    cutback_factor = 0.5
  []
[]

[Postprocessors]
  [max_sat_gas]
    type = NodalExtremeValue
    variable = sat_gas
  []
  [min_yh2o]
    type = NodalExtremeValue
    variable = yh2o
    value_type = min
  []
  [max_yh2o]
    type = NodalExtremeValue
    variable = yh2o
  []
[]

[Outputs]
  print_linear_residuals = true
  perf_graph = true
  exodus = true
    [spatial]
    type = CSV
    sync_only = true
    sync_times = '4.32e4 8.64e4 2.16e5 4.32e5 8.64e5 1.296e6 1.728e6 2.16e6 4.32e6 8.64e6 1.296e7 1.728e7 2.16e7 4.32e7 8.64e7 8.64e8'
  []
[]

[Debug]
  show_var_residual_norms = true
     # show_top_residuals = 2
     # show_execution_order = 'INITIAL TIMESTEP_BEGIN'
[]
