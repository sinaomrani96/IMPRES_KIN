# Experimental decoupled evaporation-storage scenario.
# yh2o has units kg water / m^3 bulk and is NOT a gas mass fraction in this file.
# It stores cumulative local evaporated water without advection or feedback to gas saturation.

# [Mesh]
#   type = GeneratedMesh
#   dim = 2
#   nx = 200
#   ny = 4
#   xmin = 0.15 # wellbore radius (m)
#   xmax = 60000 # reservoir outer radius (m)
#   ymin = 0
#   ymax = 10
#   bias_x = 1.06 # 0.10 m first cell; geometric growth away from the well
#   coord_type = RZ
#   rz_coord_axis = Y
# []


[Mesh]
  coord_type = RZ
  rz_coord_axis = Y

  [left_region]
    type = GeneratedMeshGenerator
    dim = 2

    nx = 10
    ny = 2

    xmin = 0.15
    xmax = 1.15
    ymin = 0
    ymax = 10

    # bias_x = 2.0
    subdomain_ids = 0
  []

  [right_region]
    type = GeneratedMeshGenerator
    dim = 2

    nx = 100
    ny = 2

    xmin = 1.15
    xmax = 60000
    ymin = 0
    ymax = 10

    # Starts at approximately 40.96 m and then grows smoothly
    bias_x = 1.0422847288
    subdomain_ids = 1
  []

  [stitch]
    type = StitchMeshGenerator
    inputs = 'left_region right_region'
    stitch_boundaries_pairs = 'right left'
    clear_stitched_boundary_ids = true
  []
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
  [bounds_dummy1]
    order = FIRST
    family = LAGRANGE
  []
  # Fixed zero used by the phase-composition material.  The nonlinear yh2o
  # variable below is cumulative evaporated mass and must not enter this material.
  [gas_water_fraction_zero]
    order = FIRST
    family = LAGRANGE
    initial_condition = 0
  []
  [massfrac_salt_in_liquid]
    family = MONOMIAL
    order = CONSTANT
  []
  [massfrac_gas_water_in_liquid]
    family = MONOMIAL
    order = CONSTANT
  []
  [massfrac_liquid_water_in_liquid]
    family = MONOMIAL
    order = CONSTANT
  []
  [massfrac_co2_in_liquid]
    family = MONOMIAL
    order = CONSTANT
  []
  [massfrac_salt_in_gas]
    family = MONOMIAL
    order = CONSTANT
  []
  [massfrac_water_vapor_in_gas]
    family = MONOMIAL
    order = CONSTANT
  []
  [massfrac_liquid_water_in_gas]
    family = MONOMIAL
    order = CONSTANT
  []
  [massfrac_co2_in_gas]
    family = MONOMIAL
    order = CONSTANT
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
  [c_halite]
    order = CONSTANT
    family = MONOMIAL
  []
  [poro]
    order = CONSTANT
    family = MONOMIAL
  []
    [perm]
    order = CONSTANT
    family = MONOMIAL
  []
[]

[AuxKernels]
  [massfrac_salt_in_liquid]
    type = PorousFlowPropertyAux
    variable = massfrac_salt_in_liquid
    property = mass_fraction
    phase = 0
    fluid_component = 0
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [massfrac_gas_water_in_liquid]
    type = PorousFlowPropertyAux
    variable = massfrac_gas_water_in_liquid
    property = mass_fraction
    phase = 0
    fluid_component = 1
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [massfrac_liquid_water_in_liquid]
    type = PorousFlowPropertyAux
    variable = massfrac_liquid_water_in_liquid
    property = mass_fraction
    phase = 0
    fluid_component = 2
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [massfrac_co2_in_liquid]
    type = PorousFlowPropertyAux
    variable = massfrac_co2_in_liquid
    property = mass_fraction
    phase = 0
    fluid_component = 3
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [massfrac_salt_in_gas]
    type = PorousFlowPropertyAux
    variable = massfrac_salt_in_gas
    property = mass_fraction
    phase = 1
    fluid_component = 0
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [massfrac_water_vapor_in_gas]
    type = PorousFlowPropertyAux
    variable = massfrac_water_vapor_in_gas
    property = mass_fraction
    phase = 1
    fluid_component = 1
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [massfrac_liquid_water_in_gas]
    type = PorousFlowPropertyAux
    variable = massfrac_liquid_water_in_gas
    property = mass_fraction
    phase = 1
    fluid_component = 2
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [massfrac_co2_in_gas]
    type = PorousFlowPropertyAux
    variable = massfrac_co2_in_gas
    property = mass_fraction
    phase = 1
    fluid_component = 3
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [c_halite]
    type = MaterialRealAux
    variable = c_halite
    property = PorousFlow_kinetic_halite_volume_fraction_nodal
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [poro]
    type = PorousFlowPropertyAux
    variable = poro
    property = porosity
    execute_on = 'timestep_end'
  []
  [perm]
    type = PorousFlowPropertyAux
    variable = perm
    property = permeability
    execute_on = 'timestep_end'
  []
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
    # scaling = 1e5
  []
  [sat_gas]
    initial_condition = 0
    # scaling = 1e4
  []
  # Cumulative local evaporated-water mass, kg/m^3 bulk.
  # This is intentionally outside the PorousFlowDictator.
  [yh2o]
    initial_condition = 0
    scaling = 1e3
  []
  [xsalt]
    initial_condition = 0.15
  []
  [solid_salt]
    initial_condition = 0
    scaling = 1e6
  []
[]

[Bounds]
  # [yh2o_upper_bound]
  #   type = ConstantBounds
  #   variable = bounds_dummy
  #   bounded_variable = yh2o
  #   bound_type = upper
  #   bound_value = 0.0023
  # []
  [yh2o_lower_bound]
    type = ConstantBounds
    variable = bounds_dummy
    bounded_variable = yh2o
    bound_type = lower
    bound_value = 0
  []
  [solid_lower_bound]
    type = ConstantBounds
    variable = bounds_dummy1
    bounded_variable = solid_salt
    bound_type = lower
    bound_value = 0
  []
  [solid_salt_upper]
    type = ConstantBounds
    variable = bounds_dummy1
    bounded_variable = solid_salt
    bound_type = upper
    bound_value = 259.8
  []
[]

[Kernels]
  [mass0]
    type = PorousFlowMassTimeDerivative
    variable = pp_liq
    fluid_component = 2
  []
  [flux0]
    # type = PorousFlowAdvectiveFlux
    # variable = pp_liq
    # fluid_component = 2
    type = PorousFlowFluxLimitedTVDAdvection
    variable = pp_liq
    advective_flux_calculator = flux0ad
  []
  [mass1]
    type = PorousFlowMassTimeDerivative
    variable = sat_gas
    fluid_component = 3
  []
  [flux1]
    # type = PorousFlowAdvectiveFlux
    # variable = sat_gas
    # fluid_component = 3
    type = PorousFlowFluxLimitedTVDAdvection
    variable = sat_gas
    advective_flux_calculator = flux1ad
  []
  # Store cumulative evaporated water exactly like the explicit solid-salt mass.
  # No advective or dispersive kernel is applied to yh2o in this experiment.
  [yh2o_dt]
    type = ImpresKinKineticPrecipitateMassTimeDerivative
    variable = yh2o
  []
  [evaporation]
    # type = ImpresKinKineticWaterEvaporation
    type = ImpresKinKineticWaterEvaporationCurrentPorosity
    variable = yh2o
    xnacl = xsalt
    rate_coefficient = 1e-3
    minimum_gas_saturation = 1e-16
    # fluid_state = fs
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 1
    co2_component = 3
    temperature_unit = Celsius
  []
  [evaporation_liquid_water_sink]
    # type = ImpresKinKineticWaterEvaporation
    type = ImpresKinKineticWaterEvaporationCurrentPorosity
    variable = pp_liq
    xnacl = xsalt
    rate_coefficient = 1e-3
    minimum_gas_saturation = 1e-16
    # fluid_state = fs
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 1
    co2_component = 3
    source_sign = -1
    temperature_unit = Celsius
  []
  [mass2]
    type = PorousFlowMassTimeDerivative
    variable = xsalt
    fluid_component = 0
  []
  [flux2]
    # type = PorousFlowAdvectiveFlux
    # variable = xsalt
    # fluid_component = 0
    type = PorousFlowFluxLimitedTVDAdvection
    variable = xsalt
    advective_flux_calculator = flux3ad
  []
  [salt_precipitation_sink]
    # type = ImpresKinKineticSaltPrecipitation
    type = ImpresKinKineticSaltPrecipitationCurrentPorosity
    variable = xsalt
    xnacl = xsalt
    rate_coefficient = 1e-3
    dissolution_rate_coefficient = 1e-100
    solid_salt = solid_salt
    brine_fp = brine
    liquid_phase = 0
    temperature_unit = Celsius
    source_sign = -1
  []
  [solid_salt_dt]
    type = ImpresKinKineticPrecipitateMassTimeDerivative
    # type = MassLumpedTimeDerivative
    variable = solid_salt
    # lumping = true
  []
  [salt_precipitation_source]
    # type = ImpresKinKineticSaltPrecipitation
    type = ImpresKinKineticSaltPrecipitationCurrentPorosity
    variable = solid_salt
    xnacl = xsalt
    rate_coefficient = 1e-3
    dissolution_rate_coefficient = 1e-100
    solid_salt = solid_salt
    brine_fp = brine
    liquid_phase = 0
    temperature_unit = Celsius
    source_sign = 1
  []
[]

[UserObjects]
  [dictator]
    type = PorousFlowDictator
    porous_flow_vars = 'pp_liq sat_gas xsalt'
    number_fluid_phases = 2
    number_fluid_components = 4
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
  [pls_total_outflow_mass]
    type = PorousFlowSumQuantity
  []
  [pls1_total_outflow_mass]
    type = PorousFlowSumQuantity
  []
  [pls2_total_outflow_mass]
    type = PorousFlowSumQuantity
  []
  [flux0ad]
    type = PorousFlowAdvectiveFluxCalculatorUnsaturatedMultiComponent
    flux_limiter_type = VanLeer
    phase = 0
    fluid_component= 2
  []
  [flux1ad]
    type = PorousFlowAdvectiveFluxCalculatorUnsaturatedMultiComponent
    flux_limiter_type = VanLeer
    phase = 1
    fluid_component= 3
  []
  [flux3ad]
    type = PorousFlowAdvectiveFluxCalculatorUnsaturatedMultiComponent
    flux_limiter_type = VanLeer
    phase = 0
    fluid_component= 0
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
  []
  [ps]
    type = PorousFlow2PhasePS
    phase0_porepressure = pp_liq
    phase1_saturation = sat_gas
    capillary_pressure = pc
  []
  [massfrac]
    type = ImpresKinEvaporationMassFraction
    xnacl = xsalt
    # Gas composition is dry CO2 and is independent of cumulative yh2o.
    yh2o = gas_water_fraction_zero
    liquid_phase = 0
    gas_phase = 1
    salt_component = 0
    liquid_water_component = 2
    gas_water_component = 1
    liquid_co2_component = 3
    gas_co2_component = 3
  []
  [brine]
    type = PorousFlowBrine
    compute_enthalpy = false
    compute_internal_energy = false
    xnacl = xsalt
    phase = 0
  []
  [co2]
    type = PorousFlowSingleComponentFluid
    compute_enthalpy = false
    compute_internal_energy = false
    fp = co2
    phase = 1
  []
  [kinetic_halite]
    type = ImpresKinKineticHaliteVolumeFraction
    solid_salt = solid_salt
    halite_density = 2165
  []
  # [porosity]
  #   type = PorousFlowPorosity
  #   porosity_zero = 0.12
  #   chemical_equilibrium = true
  #   equilibrium_mineral = kinetic_halite_volume_fraction
  #   porosity_min = 1e-4
  # []
  [porosity]
    type = ImpresKinPorosityCurrentMineral
    porosity_zero = 0.12
    chemical_equilibrium = true
    equilibrium_mineral = kinetic_halite_volume_fraction
    porosity_min = 1e-4
  []
  # [porosity]
  #   type = PorousFlowPorosityConst
  #   porosity = 0.12
  # []
  # [permeability]
  #   type = PorousFlowPermeabilityConst
  #   permeability = '1e-13 0 0 0 1e-14 0 0 0 1e-13'
  # []
  [permeability]
    type = ImpresKinPermeabilityKozenyCarmanPorosityZero
    porosity_zero = 0.12
    k_anisotropy = '1 0 0 0 0.1 0 0 0 1'
    A = 1e-13
    m = 3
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
[]


[DiracKernels]
  [pls]
    type = PorousFlowPolyLineSink
    fluid_phase = 1
    line_length = 10
    SumQuantityUO = pls_total_outflow_mass
    variable = sat_gas
    p_or_t_vals = '-1E9 1E9'
    fluxes = '-1.5e-2 -1.5e-2'
    line_base = '1 0.15 0'
    line_direction = '0 1 0'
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
    variable = pp_liq
    function = injection_rate
  []
  [brine_out]
    type = PorousFlowPiecewiseLinearSink
    boundary = right
    variable = xsalt
    multipliers = '0 1e9'
    pt_vals = '0 1e9'
    fluid_phase = 0
    # flux_function = 1e-9
    use_mobility = true
    use_relperm = true
    mass_fraction_component = 0
  []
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
    y = '0  -1.6e-3    0'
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
  active = preferred1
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
  # dtmax = 2.5e4
  # nl_max_its = 20
  l_max_its = 100
  # nl_abs_tol = 5e-6
  # dtmax = 2.5e4 # cap on the step.  The local-equilibrium path is robust enough
  # line_search = basic
        [TimeStepper]
        type = IterationAdaptiveDT
        time_t = '0.0  1.0e6 1.1e6 6.2208e+07'
        time_dt = '1 2.5e5 1e2 1e2'
        dt = 1
      []
  # [TimeStepper]
  #   type = IterationAdaptiveDT
  #   dt = 1
  #   growth_factor = 1.5 # native path takes the front without cutbacks
  #   cutback_factor = 0.5
  # []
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
  [p_well]
    type = PointValue
    point = '60000 0 0'
    variable = pp_liq
    execute_on = 'initial timestep_begin' # lagged feedback for injection_rate
  []
  # yh2o already has units kg/m^3 bulk, so its domain integral is kg.
  [mass_gas_water]
    type = ElementIntegralVariablePostprocessor
    variable = yh2o
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [mass_dissolved_salt]
    type = PorousFlowFluidMass
    fluid_component = 0
    phase = 0
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [mass_liquid_water]
    type = PorousFlowFluidMass
    fluid_component = 2
    phase = 0
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [mass_co2]
    type = PorousFlowFluidMass
    fluid_component = 3
    phase = 1
    execute_on = 'INITIAL TIMESTEP_END'
  []

  # solid_salt already has units kg/m^3 bulk
  [mass_solid_salt]
    type = ElementIntegralVariablePostprocessor
    variable = solid_salt
    execute_on = 'INITIAL TIMESTEP_END'
  []

  # Conserved combined quantities
  [mass_total_water]
    type = ParsedPostprocessor
    pp_names = 'mass_gas_water mass_liquid_water'
    expression = 'mass_gas_water + mass_liquid_water'
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [mass_total_salt]
    type = ParsedPostprocessor
    pp_names = 'mass_dissolved_salt mass_solid_salt'
    expression = 'mass_dissolved_salt + mass_solid_salt'
    execute_on = 'INITIAL TIMESTEP_END'
  []

  # Changes relative to t = 0
  [delta_water]
    type = ChangeOverTimePostprocessor
    postprocessor = mass_total_water
    change_with_respect_to_initial = true
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [delta_salt]
    type = ChangeOverTimePostprocessor
    postprocessor = mass_total_salt
    change_with_respect_to_initial = true
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [delta_co2]
    type = ChangeOverTimePostprocessor
    postprocessor = mass_co2
    change_with_respect_to_initial = true
    execute_on = 'INITIAL TIMESTEP_END'
  []

  # PorousFlowPolyLineSink already stores signed mass for each timestep.
  # Positive = production/outflow; negative = injection.
  [pls_mass_this_step]
    type = PorousFlowPlotQuantity
    uo = pls_total_outflow_mass
    execute_on = TIMESTEP_END
  []
  [pls_mass_cumulative]
    type = CumulativeValuePostprocessor
    postprocessor = pls_mass_this_step
    execute_on = TIMESTEP_END
  []

  # # Signed rate imposed by FunctionNeumannBC.
  # # Positive function = mass added; negative = mass removed.
  # [right_bc_signed_rate]
  #   type = FunctionSideIntegral
  #   boundary = right
  #   function = injection_rate
  #   execute_on = TIMESTEP_END
  # []
  # [right_bc_signed_mass]
  #   type = TimeIntegratedPostprocessor
  #   value = right_bc_signed_rate
  #   time_integration_scheme = implicit-euler
  #   execute_on = TIMESTEP_END
  # []

  [water_balance_error]
    type = ParsedPostprocessor
    pp_names = 'delta_water'
    expression = 'delta_water'
  []

  [salt_balance_error]
    type = ParsedPostprocessor
    pp_names = 'delta_salt'
    expression = 'delta_salt'
  []

  [co2_balance_error]
    type = ParsedPostprocessor
    pp_names = 'delta_co2 pls_mass_cumulative'
    expression = 'delta_co2 + pls_mass_cumulative'
  []

  [overall_mass_balance_error]
    type = ParsedPostprocessor
    pp_names = 'delta_water delta_salt delta_co2 pls_mass_cumulative'
    expression = 'delta_water + delta_salt + delta_co2 + pls_mass_cumulative'
  []
[]

[Outputs]
  file_base = evaporated_water_storage
  print_linear_residuals = true
  perf_graph = true
  exodus = true
  [spatial]
    type = CSV
    sync_only = true
    sync_times = '4.32e4 8.64e4 2.16e5 4.32e5 8.64e5 1.296e6 1.728e6 2.16e6 4.32e6 8.64e6 1.296e7 1.728e7 2.16e7 4.32e7 6.2208e+07 8.64e7 6.2208e+08 8.64e8'
  []
  [mass_balance]
    type = CSV
    execute_on = 'INITIAL TIMESTEP_END'
    file_base = evaporated_water_storage_mass_balance
  []
[]

[Debug]
  show_var_residual_norms = true
     # show_top_residuals = 2
     # show_execution_order = 'INITIAL TIMESTEP_BEGIN'
[]
