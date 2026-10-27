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

[Debug]
  show_var_residual_norms = true
[]

[GlobalParams]
  PorousFlowDictator = dictator
  gravity = '0 0 0'
  temperature = temperature
  log_extension = false
[]

[Variables]
  [pgas]
    family = MONOMIAL
    order = CONSTANT
    fv = true
    initial_condition = 12e6
  []
  [z]
    family = MONOMIAL
    order = CONSTANT
    fv = true
    scaling = 1e4
    initial_condition = 0
  []
[]

[AuxVariables]
  [xnacl]
    family = MONOMIAL
    order = CONSTANT
    fv = true
    initial_condition = 0.0
  []
  [temperature]
    family = MONOMIAL
    order = CONSTANT
    fv = true
    initial_condition = 50
  []
  [porosity]
    family = MONOMIAL
    order = CONSTANT
    fv = true
    # initial_from_file_var = porosity
  []
  [porosity_times_thickness]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [permeability]
    family = MONOMIAL
    order = CONSTANT
    fv = true
    # initial_from_file_var = permeability
  []
  [permeability_times_thickness]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [saturation_water]
    family = MONOMIAL
    order = CONSTANT
  []
  [saturation_gas]
    family = MONOMIAL
    order = CONSTANT
  []
  [pressure_water]
    family = MONOMIAL
    order = CONSTANT
  []
  [pc]
    family = MONOMIAL
    order = CONSTANT
  []
  [x0_water]
    order = CONSTANT
    family = MONOMIAL
  []
  [x0_gas]
    order = CONSTANT
    family = MONOMIAL
  []
  [x1_water]
    order = CONSTANT
    family = MONOMIAL
  []
  [x1_gas]
    order = CONSTANT
    family = MONOMIAL
  []
  [density_water]
    order = CONSTANT
    family = MONOMIAL
  []
  [density_gas]
    order = CONSTANT
    family = MONOMIAL
  []
[]

[AuxKernels]
  [pressure_water]
    type = ADPorousFlowPropertyAux
    variable = pressure_water
    property = pressure
    phase = 0
    execute_on = 'initial timestep_end'
  []
  [saturation_water]
    type = ADPorousFlowPropertyAux
    variable = saturation_water
    property = saturation
    phase = 0
    execute_on = 'initial timestep_end'
  []
  [saturation_gas]
    type = ADPorousFlowPropertyAux
    variable = saturation_gas
    property = saturation
    phase = 1
    execute_on = 'initial timestep_end'
  []
  [density_water]
    type = ADPorousFlowPropertyAux
    variable = density_water
    property = density
    phase = 0
    execute_on = 'initial timestep_end'
  []
  [density_gas]
    type = ADPorousFlowPropertyAux
    variable = density_gas
    property = density
    phase = 1
    execute_on = 'initial timestep_end'
  []
  [x1_water]
    type = ADPorousFlowPropertyAux
    variable = x1_water
    property = mass_fraction
    phase = 0
    fluid_component = 1
    execute_on = 'initial timestep_end'
  []
  [x1_gas]
    type = ADPorousFlowPropertyAux
    variable = x1_gas
    property = mass_fraction
    phase = 1
    fluid_component = 1
    execute_on = 'initial timestep_end'
  []
  [x0_water]
    type = ADPorousFlowPropertyAux
    variable = x0_water
    property = mass_fraction
    phase = 0
    fluid_component = 0
    execute_on = 'initial timestep_end'
  []
  [x0_gas]
    type = ADPorousFlowPropertyAux
    variable = x0_gas
    property = mass_fraction
    phase = 1
    fluid_component = 0
    execute_on = 'initial timestep_end'
  []
  [pc]
    type = ADPorousFlowPropertyAux
    variable = pc
    property = capillary_pressure
    execute_on = 'initial timestep_end'
  []
[]

[FVKernels]
  [mass0]
    type = FVPorousFlowMassTimeDerivative
    variable = pgas
    fluid_component = 0
  []
  [flux0]
    type = FVPorousFlowAdvectiveFlux
    variable = pgas
    fluid_component = 0
  []
  [diff0]
    type = FVPorousFlowDispersiveFlux
    variable = pgas
    fluid_component = 0
    disp_long = '0 0'
    disp_trans = '0 0'
  []
  [mass1]
    type = FVPorousFlowMassTimeDerivative
    variable = z
    fluid_component = 1
  []
  [flux1]
    type = FVPorousFlowAdvectiveFlux
    variable = z
    fluid_component = 1
  []
  [diff1]
    type = FVPorousFlowDispersiveFlux
    variable = z
    fluid_component = 1
    disp_long = '0 0'
    disp_trans = '0 0'
  []
[]

# [DiracKernels]
#   [injector1]
#     type = ConstantPointSource
#     point = '0.15 5 0'
#     value = 1e-2
#     variable = z
#   []
# []


# [BCs]
#   [inject_co2]
#     type = PorousFlowSink # Bypasses the PorousFlow material face loop
#     boundary = left
#     variable = z
#     # flux_function = gasfunc
#   []
# []

[Functions]
  [gasfunc]
    type = PiecewiseConstant
    x = '-10000  0     6.3072e7'
    y = '0  -1.6e-3    0'
    direction = LEFT_INCLUSIVE
  []
[]


[FVBCs]
  # [pressure_top]
  #   type = FVPorousFlowAdvectiveFluxBC
  #   boundary = right
  #   porepressure_value = 12e6
  #   variable = pgas
  # []
  [left_u]
    type = FVNeumannBC
    boundary = left
    value = 1.6e-3
    # function = gasfunc
    variable = z
  []
[]

[FluidProperties]
  [water]
    type = Water97FluidProperties
  []
  [watertab]
    type = TabulatedBicubicFluidProperties
    fp = water
    save_file = false
    pressure_min = 1e4
    pressure_max = 5e7
    num_p = 300
    temperature_min = 273.15
    temperature_max = 573.15

  []
  [co2]
    type = CO2FluidProperties
  []
  [co2tab]
    type = TabulatedBicubicFluidProperties
    fp = co2
    save_file = false
    pressure_min = 1e4
    pressure_max = 5e7
    num_p = 300
  []
  [brine]
    type = BrineFluidProperties
    water_fp = watertab
  []
[]

[UserObjects]
  [dictator]
    type = PorousFlowDictator
    porous_flow_vars = 'pgas z'
    number_fluid_phases = 2
    number_fluid_components = 2
  []
  [pc]
    type = PorousFlowCapillaryPressureBC
    pe = 1e3
    lambda = 0.7
    pc_max = 1e6
    sat_lr = 0.23
  []
  [fs]
    type = ImpresKinBrineCO2
    brine_fp = brine
    co2_fp = co2tab
    capillary_pressure = pc
    # salt_component = 2 # xnacl is the conserved total-salt component
    precipitate_salt = false # enable local-equilibrium halite precipitation
  []
  [pctmp]
    type = PorousFlowCapillaryPressureConst
    pc = 0
  []
[]

[Materials]
  [temperature]
    type = ADPorousFlowTemperature
    temperature = temperature
  []
  [brineco2]
    type = ADPorousFlowFluidState
    gas_porepressure = pgas
    z = z
    temperature_unit = Celsius
    xnacl = xnacl
    fluid_state = fs
    capillary_pressure = pc
  []
  [porosity]
    type = ADPorousFlowPorosityConst
    porosity = 0.12
  []
  [permeability]
    type = ADPorousFlowPermeabilityKozenyCarman
    poroperm_function = kozeny_carman_phi0
    phi0 = 0.12
    k0 = 1e-13
    m = 2
    n = 3
    k_anisotropy = '1 0 0  0 0.1 0  0 0 1'
  []
  [diffcoeff]
    type = ADPorousFlowDiffusivityConst
    tortuosity = '1 1'
    diffusion_coeff = '2e-9 2e-9 0 0'
  []
  [relperm0]
    type = ADPorousFlowRelativePermeabilityBC
    phase = 0
    s_res = 0.23
    sum_s_res = 0.23
    lambda = 1.2
  []
  [relperm1]
    type = ADPorousFlowRelativePermeabilityBC
    phase = 1
    s_res = 0.0
    sum_s_res = 0.23
    nw_phase = true
    lambda = 2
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
        petsc_options_value = 'lu NONZERO mumps vinewtonssls nonzero l2'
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
  end_time = 8.64e8 # 10 days - the halite bank keeps marching radially outward as
  # the dry-out front advances (it does not freeze, so there is always an active
  # front to resolve)
  nl_max_its = 20
  l_max_its = 100
  nl_abs_tol = 1e-7
  # dtmax = 2.5e4 # cap on the step.  The local-equilibrium path is robust enough
  # that this binds for most of the run; the dry-out front (each cell's
  # saturation_gas -> 1) is smooth and the radial geometry slows it with radius,
  # so it tolerates large steps.  Push higher if a rerun stays cut-back-free; the
  # saturation front is the only place that would object.
  # line_search = basic
  [TimeStepper]
    type = IterationAdaptiveDT
    dt = 1
    growth_factor = 1.5 # native path takes the front without cutbacks
    cutback_factor = 0.5
  []
[]

[Postprocessors]
  [co2mass]
    type = FVPorousFlowFluidMass
    fluid_component = 1
  []
[]

# [Executioner]
#   type = Transient
#   solve_type = NEWTON
#   dtmax = 60
#   start_time = 0
#   end_time = 4.32e5
#   nl_rel_tol = 1e-6
#   nl_abs_tol = 1e-8
#   nl_max_its = 15
#   l_tol = 1e-5
#   l_abs_tol = 1e-8
#   # line_search = none # Can be a useful option for this problem
#   [TimeSteppers]
#     [time]
#       type = FunctionDT
#       growth_factor = 2
#       cutback_factor_at_failure = 0.5
#       function = 'if(t<1.8e4, 2, if(t<3.6e4, 20, 60))'
#     []
#   []
# []


[Outputs]
  print_linear_residuals = false
  perf_graph = true
  exodus = true
  [csv]
     type = CSV
  []
[]
