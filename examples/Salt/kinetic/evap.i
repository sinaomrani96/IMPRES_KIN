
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
  [massfrac_ph0_sp0]
    initial_condition = 0
  []
  [massfrac_ph0_sp1]
    initial_condition = 0
  []
  [massfrac_ph0_sp2]
    initial_condition = 1
  []
  [massfrac_ph0_sp3]
    initial_condition = 0
  []
  [massfrac_ph1_sp0]
    initial_condition = 0
  []
  [massfrac_ph1_sp1]
    initial_condition = 0
  []
  [massfrac_ph1_sp2]
    initial_condition = 0
  []
  [massfrac_ph1_sp3]
    initial_condition = 1
  []
  [massfrac_ph0_sp00]
    initial_condition = 0
    family = MONOMIAL
    order = CONSTANT
  []
  [massfrac_ph0_sp11]
    initial_condition = 0
    family = MONOMIAL
    order = CONSTANT
  []
  [massfrac_ph0_sp22]
    initial_condition = 1
    family = MONOMIAL
    order = CONSTANT
  []
  [massfrac_ph0_sp33]
    initial_condition = 0
    family = MONOMIAL
    order = CONSTANT
  []
  [massfrac_ph1_sp00]
    initial_condition = 0
    family = MONOMIAL
    order = CONSTANT
  []
  [massfrac_ph1_sp11]
    initial_condition = 0
    family = MONOMIAL
    order = CONSTANT
  []
  [massfrac_ph1_sp22]
    initial_condition = 0
    family = MONOMIAL
    order = CONSTANT
  []
  [massfrac_ph1_sp33]
    initial_condition = 1
    family = MONOMIAL
    order = CONSTANT
  []
  # [xnacl]
  #   initial_condition = 0.15
  #   family = MONOMIAL
  #   order = CONSTANT
  # []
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
  [bounds_dummy]
    order = FIRST
    family = LAGRANGE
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
  [massfrac_ph0_sp0]
    type = PorousFlowPropertyAux
    property = mass_fraction
    variable = massfrac_ph0_sp00
    phase = 0
    fluid_component = 0
    execute_on = 'initial timestep_end'
  []
  [massfrac_ph0_sp1]
    type = PorousFlowPropertyAux
    property = mass_fraction
    variable = massfrac_ph0_sp11
    phase = 0
    fluid_component = 1
    execute_on = 'initial timestep_end'
  []
  [massfrac_ph0_sp2]
    type = PorousFlowPropertyAux
    property = mass_fraction
    variable = massfrac_ph0_sp22
    phase = 0
    fluid_component = 2
    execute_on = 'initial timestep_end'
  []
  [massfrac_ph0_sp3]
    type = PorousFlowPropertyAux
    property = mass_fraction
    variable = massfrac_ph0_sp33
    phase = 0
    fluid_component = 3
    execute_on = 'initial timestep_end'
  []
  [massfrac_ph1_sp0]
    type = PorousFlowPropertyAux
    property = mass_fraction
    variable = massfrac_ph1_sp00
    phase = 1
    fluid_component = 0
    execute_on = 'initial timestep_end'
  []
  [massfrac_ph1_sp1]
    type = PorousFlowPropertyAux
    property = mass_fraction
    variable = massfrac_ph1_sp11
    phase = 1
    fluid_component = 1
    execute_on = 'initial timestep_end'
  []
  [massfrac_ph1_sp2]
    type = PorousFlowPropertyAux
    property = mass_fraction
    variable = massfrac_ph1_sp22
    phase = 1
    fluid_component = 2
    execute_on = 'initial timestep_end'
  []
  [massfrac_ph1_sp3]
    type = PorousFlowPropertyAux
    property = mass_fraction
    variable = massfrac_ph1_sp33
    phase = 1
    fluid_component = 3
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
  [xnacl]
    initial_condition = 0.15
  []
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
    fluid_component = 3
  []
  [flux1]
    type = PorousFlowAdvectiveFlux
    variable = sat_gas
    fluid_component = 3
  []
  [mass2]
    type = PorousFlowMassTimeDerivative
    variable = xnacl
    fluid_component = 1
  []
  [flux2]
    type = PorousFlowAdvectiveFlux
    variable = xnacl
    fluid_component = 1
  []
  # [salt_precipitation]
  #   type = ImpresKinKineticSaltPrecipitation
  #   variable = xnacl
  #   xnacl = xnacl
  #   rate_coefficient = 1e-5
  #   solubility = 0.27
  #   # brine_fp = brine
  #   liquid_phase = 0
  #   temperature_unit = Celsius
  # []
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
  # [evaporation]
  #   type = ImpresKinKineticWaterEvaporation
  #   variable = yh2o
  #   xnacl = xnacl
  #   rate_coefficient = 1e-5
  #   minimum_gas_saturation = 4e-1
  #   # fluid_state = fs
  #   gas_water_mass_fraction_limit = 0.004
  #   liquid_phase = 0
  #   gas_phase = 1
  #   water_component = 0
  #   co2_component = 3
  #   temperature_unit = Celsius
  # []
  # [evaporation_liquid_water_sink]
  #   type = ImpresKinKineticWaterEvaporation
  #   variable = pp_liq
  #   xnacl = xnacl
  #   rate_coefficient = 1e-5
  #   minimum_gas_saturation = 4e-1
  #   # fluid_state = fs
  #   gas_water_mass_fraction_limit = 0.004
  #   liquid_phase = 0
  #   gas_phase = 1
  #   water_component = 0
  #   co2_component = 3
  #   source_sign = -1
  #   temperature_unit = Celsius
  # []

  [evaporation]
    type = ImpresKinKineticWaterEvaporation
    variable = yh2o
    xnacl = xnacl
    rate_coefficient = 1e-3
    minimum_gas_saturation = 1e-2
    # fluid_state = fs
    gas_water_mass_fraction_limit = 0.0022
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    co2_component = 3
    temperature_unit = Celsius
  []
  [evaporation_liquid_water_sink]
    type = ImpresKinKineticWaterEvaporation
    variable = pp_liq
    xnacl = xnacl
    rate_coefficient = 1e-3
    minimum_gas_saturation = 1e-2
    # fluid_state = fs
    gas_water_mass_fraction_limit = 0.0022
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    co2_component = 3
    source_sign = -1
    temperature_unit = Celsius
  []
  # Gas-basis alternative that follows rho_gas * S_gas * Q_gas = -rho_liq * S_liq * Q_liq.
  # Keep the two active ImpresKinKineticWaterEvaporation blocks above for the current version.
  # [evaporation_phase_transfer]
  #   type = PorousFlowKineticWaterEvaporationPhaseTransfer
  #   variable = yh2o
  #   xnacl = xnacl
  #   rate_coefficient = 1e-5
  #   # fluid_state = fs
  #   gas_water_mass_fraction_limit = 0.004
  #   liquid_phase = 0
  #   gas_phase = 1
  #   rate_phase = 1
  #   donor_phase = 0
  #   minimum_donor_saturation = 0
  #   water_component = 0
  #   temperature_unit = Celsius
  # []
  # [evaporation_phase_transfer_liquid_water_sink]
  #   type = PorousFlowKineticWaterEvaporationPhaseTransfer
  #   variable = pp_liq
  #   xnacl = xnacl
  #   rate_coefficient = 1e-5
  #   # fluid_state = fs
  #   gas_water_mass_fraction_limit = 0.004
  #   liquid_phase = 0
  #   gas_phase = 1
  #   rate_phase = 1
  #   donor_phase = 0
  #   minimum_donor_saturation = 0
  #   water_component = 0
  #   source_sign = -1
  #   temperature_unit = Celsius
  # []
[]

[UserObjects]
  [dictator]
    type = PorousFlowDictator
    porous_flow_vars = 'pp_liq sat_gas xnacl yh2o'
    number_fluid_phases = 2
    number_fluid_components = 4
  []
  # [pc]
  #   type = PorousFlowCapillaryPressureConst
  #   pc = 0
  #   # sat_lr = 0.2
  # []
  # [pc]
  #   type = PorousFlowCapillaryPressureVG
  #   m = 0.9
  #   alpha = 1e-2
  #   pc_max = 1e8
  #   sat_lr = 0.2
  #   # s_scale = 0.5
  # []
  # [pc]
  #   type = PorousFlowCapillaryPressureBC
  #   lambda = 0.7
  #   pe = 1e4
  # []
    [pc]
    type = PorousFlowCapillaryPressureVG
    alpha = 5.099e-5
    m = 0.457
    sat_lr = 0.0
    pc_max = 1e7
  []
  # [fs0]
  #   type = ImpresKinBrineCO2
  #   brine_fp = brine
  #   co2_fp = co2
  #   capillary_pressure = pc
  #   salt_component = 2 # xnacl is the conserved total-salt component
  #   precipitate_salt = true # enable local-equilibrium halite precipitation
  # []
  [pctmp]
    # Constant capillary pressure fed ONLY to the [brineco2] PorousFlowFluidState
    # material (NOT to the fluid-state UO fs, which keeps the VG pc above).  This
    # zeroes dpc/dS in the material so the steep VG capillary derivative does not
    # enter the SMP analytic Jacobian / liquid-flux linearisation near dry-out -
    # the key to clean NEWTON+SMP convergence.  See the header "Robustness" note.
    type = PorousFlowCapillaryPressureConst
    pc = 0
  []
  [fs]
    type = ImpresKinBrineCO2
    brine_fp = brine
    co2_fp = co2
    capillary_pressure = pc
  []
  [pls_total_outflow_mass]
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
    xnacl = xnacl
    yh2o = yh2o
    liquid_phase = 0
    gas_phase = 1
    salt_component = 1
    liquid_water_component = 2
    gas_water_component = 0
    liquid_co2_component = 3
    gas_co2_component = 3
  []
  # [massfrac]
  #   type = PorousFlowMassFraction
  #   mass_fraction_vars = 'massfrac_ph0_sp0 massfrac_ph1_sp0'
  # []
  [brine]
    type = PorousFlowBrine
    compute_enthalpy = false
    compute_internal_energy = false
    xnacl = xnacl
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
    porosity = 0.1
  []
  [permeability]
    type = PorousFlowPermeabilityConst
    permeability = '1e-12 0 0 0 1e-12 0 0 0 1e-12'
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
  [relperm0]
    type = PorousFlowRelativePermeabilityBC
    phase = 0
    lambda = 2
    s_res = 0.2
    sum_s_res = 0.3
  []
  [relperm1]
    type = PorousFlowRelativePermeabilityBC
    phase = 1
    lambda = 2
    nw_phase = true
    s_res = 0.1
    sum_s_res = 0.3
  []

[]

[DiracKernels]
  [pls]
    type = PorousFlowPolyLineSink
    fluid_phase = 1
    line_length = 10
    SumQuantityUO = pls_total_outflow_mass
    variable = sat_gas
    p_or_t_vals = '-1E9 1E9'
    fluxes = '-2e-3 -2e-3'
    line_base = '1 0.15 0'
    line_direction = '0 1 0'
  []
[]
# [DiracKernels]
#   [source]
#     type = PorousFlowSquarePulsePointSource
#     variable = sat_gas
#     point = '0.15 2.2 0'
#     mass_flux = 0.0001
#   []
# []

[BCs]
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
    mass_fraction_component = 2
  []
  # [inject_co2]
  #   type = PorousFlowSink # Bypasses the PorousFlow material face loop
  #   boundary = left
  #   variable = sat_gas
  #   flux_function = gasfunc
  # []
[]


# [BCs]
#   # [pp_liq_r]
#   #   type = DirichletBC
#   #   boundary = right
#   #   variable = pp_liq
#   #   value = 12e6
#   # []
#   # [right_gas_component2]
#   #   type = PorousFlowOutflowBC
#   #   boundary = right
#   #   variable = sat_gas
#   #   mass_fraction_component = 3
#   # []
#   # [brine_out]
#   #   type = PorousFlowPiecewiseLinearSink
#   #   boundary = right
#   #   variable = pp_liq
#   #   multipliers = '0 1e9'
#   #   pt_vals = '0 1e9'
#   #   fluid_phase = 0
#   #   flux_function = 1e-3
#   #   use_mobility = true
#   #   use_relperm = true
#   #   mass_fraction_component = 0
#   # []
#   # [salt_out]
#   #   type = PorousFlowPiecewiseLinearSink
#   #   boundary = right
#   #   variable = xnacl
#   #   multipliers = '0 1e9'
#   #   pt_vals = '0 1e9'
#   #   fluid_phase = 0
#   #   flux_function = 1e-3
#   #   use_mobility = true
#   #   use_relperm = true
#   #   mass_fraction_component = 1
#   # []
#   [inject_co2]
#     type = FunctionNeumannBC # Bypasses the PorousFlow material face loop
#     boundary = left
#     variable = sat_gas
#     function = injection_rate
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
#   #   variable = xnacl
#   #   multipliers = '0 1e9'
#   #   pt_vals = '0 1e9'
#   #   fluid_phase = 0
#   #   flux_function = 1e-3
#   #   use_mobility = true
#   #   use_relperm = true
#   #   mass_fraction_component = 1
#   # []
# []



[Functions]
  [injection_rate]
    type = ParsedFunction
    # positive => injection for FunctionNeumannBC (residual = -test*func)
    expression = '(q_max / area) * 0.5 * (1.0 - tanh((p_well - p_lim) / p_scale))'
    symbol_names = 'area          q_max p_lim p_scale p_well'
    symbol_values = '0.62831853    0.05  18e6  1e6     p_well' # Hardcoded area value
  []
[]


[Postprocessors]
  # [xnacl_well]
  #   type = PointValue
  #   point = '0.15 0 0'
  #   variable = xnacl
  # []
  # [halite_well]
  #   type = PointValue
  #   point = '0.15 0 0'
  #   variable = halite
  # []
  # [porosity_well]
  #   type = PointValue
  #   point = '0.15 0 0'
  #   variable = porosity
  # []
  # [sgas_well]
  #   type = PointValue
  #   point = '0.15 0 0'
  #   variable = saturation_gas
  # []
  [p_well]
    type = PointValue
    point = '0.15 0 0'
    variable = pp_liq
    execute_on = 'initial timestep_begin' # lagged feedback for injection_rate
  []
  # # --- salt mass-conservation check ---
  # # No salt is injected, so the TOTAL salt (dissolved + solid halite) must stay
  # # constant at its initial value.  With the local-equilibrium flash this holds
  # # to solver tolerance all the way through clogging (the conserved salt is
  # # merely repartitioned dissolved <-> solid); total_salt_kg should stay flat.
  # [dissolved_salt_kg]
  #   type = PorousFlowFluidMass
  #   fluid_component = 2
  # []
  # [solid_salt_vol]
  #   type = ElementIntegralVariablePostprocessor
  #   variable = halite # m3 halite / m3 rock, integrated -> total halite volume (m3)
  # []
  # [total_salt_kg]
  #   type = ParsedPostprocessor
  #   # 2165 = halite_density default used by PorousFlowHaliteVolumeFraction and
  #   # PorousFlowPrecipitateMassTimeDerivative; must match for the balance to close
  #   expression = 'dissolved_salt_kg + 2165 * solid_salt_vol'
  #   pp_names = 'dissolved_salt_kg solid_salt_vol'
  # []
  # [timestep]
  #   type = TimePostprocessor
  #   execute_on = 'timestep_end'
  # []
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
  end_time = 6.3072e7  # 10 days - the halite bank keeps marching radially outward as
  # the dry-out front advances (it does not freeze, so there is always an active
  # front to resolve)
  nl_max_its = 20
  l_max_its = 100
  nl_abs_tol = 5e-6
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
