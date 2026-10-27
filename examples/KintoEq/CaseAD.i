# AD/FV version of the coupled kinetic evaporation and salt-precipitation model.
# solid_salt is mass of halite per unit bulk volume (kg/m^3 bulk).

[Mesh]
  coord_type = RZ
  rz_coord_axis = Y

  [left_region]
    type = GeneratedMeshGenerator
    dim = 2
    nx = 200
    ny = 1
    xmin = 0.15
    xmax = 60000
    ymin = 0
    ymax = 10
    bias_x = 1.06
  []
[]

[GlobalParams]
  PorousFlowDictator = dictator
  gravity = '0 0 0'
  temperature_unit = Celsius
[]

[Variables]
  [pp_liq]
    family = MONOMIAL
    order = CONSTANT
    fv = true
    initial_condition = 12e6
  []
  [sat_gas]
    family = MONOMIAL
    order = CONSTANT
    fv = true
    initial_condition = 0
  []
  [yh2o]
    family = MONOMIAL
    order = CONSTANT
    fv = true
    initial_condition = 0
  []
  [xsalt]
    family = MONOMIAL
    order = CONSTANT
    fv = true
    initial_condition = 0.15
  []
  [solid_salt]
    family = MONOMIAL
    order = CONSTANT
    fv = true
    initial_condition = 0
    scaling = 1e6
  []
[]

[AuxVariables]
  [bounds_dummy]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [bounds_dummy1]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []

  [pp_gas]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [sat_liq]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [sat_co2]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [c_halite]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [poro]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [perme]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [pc_curve]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [relative_permeability_liquid]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [relative_permeability_gas]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [darcy_x]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [darcy_y]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [liquid_density]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [evaporation_source_density]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [cell_area_2d]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [evaporation_rate_per_cell]
    family = MONOMIAL
    order = CONSTANT
    fv = true
  []
  [evaporated_mass_per_cell]
    family = MONOMIAL
    order = CONSTANT
    fv = true
    initial_condition = 0
  []
[]

[Bounds]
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

[FVKernels]
  [mass_liquid_water]
    type = FVPorousFlowMassTimeDerivative
    variable = pp_liq
    fluid_component = 2
  []
  [flux_liquid_water]
    type = FVPorousFlowAdvectiveFlux
    variable = pp_liq
    fluid_component = 2
  []

  [mass_co2]
    type = FVPorousFlowMassTimeDerivative
    variable = sat_gas
    fluid_component = 3
  []
  [flux_co2]
    type = FVPorousFlowAdvectiveFlux
    variable = sat_gas
    fluid_component = 3
  []

  [mass_gas_water]
    type = FVPorousFlowMassTimeDerivative
    variable = yh2o
    fluid_component = 0
  []
  [flux_gas_water]
    type = FVPorousFlowAdvectiveFlux
    variable = yh2o
    fluid_component = 0
  []
  [evaporation_gas_water_source]
    type = FVImpresKinKineticWaterEvaporationThresholdCurrentPorosity
    variable = yh2o
    xnacl = xsalt
    rate_coefficient = 1e-2
    minimum_gas_saturation = 1e-6
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    source_sign = 1
    temperature_unit = Celsius
  []
  [evaporation_liquid_water_sink]
    type = FVImpresKinKineticWaterEvaporationThresholdCurrentPorosity
    variable = pp_liq
    xnacl = xsalt
    rate_coefficient = 1e-2
    minimum_gas_saturation = 1e-6
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    source_sign = -1
    temperature_unit = Celsius
  []

  [mass_dissolved_salt]
    type = FVPorousFlowMassTimeDerivative
    variable = xsalt
    fluid_component = 1
  []
  [flux_dissolved_salt]
    type = FVPorousFlowAdvectiveFlux
    variable = xsalt
    fluid_component = 1
  []
  [salt_precipitation_sink]
    type = FVImpresKinKineticSaltPrecipitationCurrentPorosity
    variable = xsalt
    xnacl = xsalt
    solid_salt = solid_salt
    rate_coefficient = 1e-1
    dissolution_rate_coefficient = 1e-1
    brine_fp = brine
    liquid_phase = 0
    temperature_unit = Celsius
    source_sign = -1
  []

  [solid_salt_dt]
    type = FVImpresKinKineticPrecipitateMassTimeDerivative
    variable = solid_salt
  []
  [salt_precipitation_source]
    type = FVImpresKinKineticSaltPrecipitationCurrentPorosity
    variable = solid_salt
    xnacl = xsalt
    solid_salt = solid_salt
    rate_coefficient = 1e-1
    dissolution_rate_coefficient = 1e-1
    brine_fp = brine
    liquid_phase = 0
    temperature_unit = Celsius
    source_sign = 1
  []
[]

[FVBCs]
  # The original PolyLineSink follows the complete left boundary and has a spatially
  # constant flux.  Its FV equivalent is therefore a boundary flux on the same line.
  [inject_gas]
    type = FVFunctionNeumannBC
    boundary = left
    variable = sat_gas
    # FV Neumann residual is -flux, so a positive value injects mass.
    function = gas_injection_flux
  []
  [remove_water]
    type = FVFunctionNeumannBC
    boundary = right
    variable = pp_liq
    function = injection_rate
  []
[]

[AuxKernels]
  [c_halite]
    type = ParsedAux
    variable = c_halite
    coupled_variables = solid_salt
    expression = 'max(solid_salt, 0) / 2165'
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [poro]
    type = ADPorousFlowPropertyAux
    variable = poro
    property = porosity
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [perme]
    type = ADPorousFlowPropertyAux
    variable = perme
    property = permeability
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [pp_gas]
    type = ADPorousFlowPropertyAux
    variable = pp_gas
    property = pressure
    phase = 1
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [sat_liq]
    type = ADPorousFlowPropertyAux
    variable = sat_liq
    property = saturation
    phase = 0
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [sat_co2]
    type = ADPorousFlowPropertyAux
    variable = sat_co2
    property = saturation
    phase = 1
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [pc_curve]
    type = ADPorousFlowPropertyAux
    variable = pc_curve
    property = capillary_pressure
    phase = 0
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [relative_permeability_liquid]
    type = ADPorousFlowPropertyAux
    variable = relative_permeability_liquid
    property = relperm
    phase = 0
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [relative_permeability_gas]
    type = ADPorousFlowPropertyAux
    variable = relative_permeability_gas
    property = relperm
    phase = 1
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [darcy_x]
    type = ADPorousFlowDarcyVelocityComponent
    variable = darcy_x
    component = x
  []
  [darcy_y]
    type = ADPorousFlowDarcyVelocityComponent
    variable = darcy_y
    component = y
  []
  [liquid_density]
    type = ADPorousFlowPropertyAux
    variable = liquid_density
    property = density
    phase = 0
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [evaporation_source_density]
    type = ParsedAux
    variable = evaporation_source_density
    coupled_variables = 'poro sat_liq liquid_density yh2o'
    expression = 'poro * sat_liq * liquid_density * 1e-3 * max(0.0021 - yh2o, 0)'
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [cell_area_2d]
    type = VolumeAux
    variable = cell_area_2d
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [evaporation_rate_per_cell]
    type = ParsedAux
    variable = evaporation_rate_per_cell
    use_xyzt = true
    coupled_variables = 'evaporation_source_density cell_area_2d'
    expression = 'evaporation_source_density * cell_area_2d * 6.283185307179586 * x'
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [evaporated_mass_per_cell]
    type = VariableTimeIntegrationAux
    variable = evaporated_mass_per_cell
    variable_to_integrate = evaporation_rate_per_cell
    order = 1
    execute_on = TIMESTEP_END
  []
[]

[UserObjects]
  [dictator]
    type = PorousFlowDictator
    porous_flow_vars = 'pp_liq sat_gas yh2o xsalt'
    number_fluid_phases = 2
    number_fluid_components = 4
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
    fluid_property_output_file = water_fluid_properties.csv
  []
  [brine]
    type = BrineFluidProperties
    water_fp = watertab
  []
[]

[Materials]
  [temperature]
    type = ADPorousFlowTemperature
    temperature = 50
  []
  [ps]
    type = ADPorousFlow2PhasePS
    phase0_porepressure = pp_liq
    phase1_saturation = sat_gas
    capillary_pressure = pc
  []
  [massfrac]
    type = ADImpresKinEvaporationMassFraction
    xnacl = xsalt
    yh2o = yh2o
    liquid_phase = 0
    gas_phase = 1
    salt_component = 1
    liquid_water_component = 2
    gas_water_component = 0
    liquid_co2_component = 3
    gas_co2_component = 3
  []
  [brine]
    type = ADImpresKinBrine
    compute_enthalpy = false
    compute_internal_energy = false
    xnacl = xsalt
    phase = 0
  []
  [co2]
    type = ADPorousFlowSingleComponentFluid
    compute_enthalpy = false
    compute_internal_energy = false
    fp = co2
    phase = 1
  []
  [kinetic_halite]
    type = ADImpresKinKineticHaliteVolumeFraction
    solid_salt = solid_salt
    halite_density = 2165
  []
  [porosity]
    type = ADImpresKinPorosityCurrentMineral
    porosity_zero = 0.12
    chemical_equilibrium = true
    equilibrium_mineral = kinetic_halite_volume_fraction
    porosity_min = 1e-4
  []
  [permeability]
    type = ADImpresKinPermeabilityKozenyCarmanPorosityZero
    porosity_zero = 0.12
    A = 1e-13
    m = 3
    k_anisotropy = '1 0 0  0 0.1 0  0 0 1'
  []
  [relperm_water]
    type = ADPorousFlowRelativePermeabilityBC
    phase = 0
    s_res = 0.23
    sum_s_res = 0.23
    lambda = 1.2
  []
  [relperm_gas]
    type = ADPorousFlowRelativePermeabilityBC
    phase = 1
    s_res = 0
    sum_s_res = 0.23
    nw_phase = true
    lambda = 2
  []
[]

[Functions]
  [gas_injection_flux]
    type = ConstantFunction
    value = 1.5e-2
  []
  [gas_balance_flux]
    type = ConstantFunction
    # Retain the original mass-accounting convention: injection is negative.
    value = -1.5e-2
  []
  [injection_rate]
    type = ParsedFunction
    expression = '-(q_max / area) * 0.5 * (1.0 - tanh((p_lim - p_well) / p_scale))'
    symbol_names = 'area q_max p_lim p_scale p_well'
    symbol_values = '3769911.18 9e5 1.2e7 1e6 p_well'
  []
[]

[Preconditioning]
  [preferred]
    type = SMP
    full = true
    petsc_options_iname = '-pc_type -pc_factor_mat_solver_package -pc_factor_shift_type -snes_type -snes_linesearch_type'
    petsc_options_value = 'lu mumps NONZERO vinewtonssls l2'
  []
[]

[Executioner]
  type = Transient
  solve_type = NEWTON
  end_time = 6.2208e7
  nl_abs_tol = 1e-6
  nl_rel_tol = 1e-6
  nl_max_its = 30
  l_max_its = 100
  dtmax = 1e2

  [TimeStepper]
    type = IterationAdaptiveDT
    dt = 1
    growth_factor = 1.5
    cutback_factor = 0.5
  []
[]

[Postprocessors]
  [max_sat_gas]
    type = ElementExtremeValue
    variable = sat_gas
  []
  [min_yh2o]
    type = ElementExtremeValue
    variable = yh2o
    value_type = min
  []
  [max_yh2o]
    type = ElementExtremeValue
    variable = yh2o
  []
  [p_well]
    type = PointValue
    point = '60000 0 0'
    variable = pp_liq
    execute_on = 'INITIAL TIMESTEP_BEGIN'
  []

  [mass_gas_water]
    type = FVPorousFlowFluidMass
    fluid_component = 0
    phase = 1
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [mass_dissolved_salt]
    type = FVPorousFlowFluidMass
    fluid_component = 1
    phase = 0
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [mass_liquid_water]
    type = FVPorousFlowFluidMass
    fluid_component = 2
    phase = 0
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [mass_co2]
    type = FVPorousFlowFluidMass
    fluid_component = 3
    phase = 1
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [mass_solid_salt]
    type = ElementIntegralVariablePostprocessor
    variable = solid_salt
    execute_on = 'INITIAL TIMESTEP_END'
  []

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
  [gas_bc_signed_rate]
    type = FunctionSideIntegral
    boundary = left
    function = gas_balance_flux
    execute_on = TIMESTEP_END
  []
  [gas_bc_mass_cumulative]
    type = TimeIntegratedPostprocessor
    value = gas_bc_signed_rate
    time_integration_scheme = implicit-euler
    execute_on = TIMESTEP_END
  []
  [water_balance_error]
    type = ParsedPostprocessor
    pp_names = delta_water
    expression = delta_water
  []
  [salt_balance_error]
    type = ParsedPostprocessor
    pp_names = delta_salt
    expression = delta_salt
  []
  [co2_balance_error]
    type = ParsedPostprocessor
    pp_names = 'delta_co2 gas_bc_mass_cumulative'
    expression = 'delta_co2 + gas_bc_mass_cumulative'
  []
  [overall_mass_balance_error]
    type = ParsedPostprocessor
    pp_names = 'delta_water delta_salt delta_co2 gas_bc_mass_cumulative'
    expression = 'delta_water + delta_salt + delta_co2 + gas_bc_mass_cumulative'
  []
[]

[Outputs]
  print_linear_residuals = true
  perf_graph = true
  exodus = true
  [spatial]
    type = CSV
    sync_only = true
    sync_times = '4.32e4 8.64e4 2.16e5 4.32e5 8.64e5 1.296e6 1.728e6 2.16e6 4.32e6 8.64e6 1.296e7 1.728e7 2.16e7 4.32e7 6.2208e7 8.64e7 6.2208e8 8.64e8'
  []
  [mass_balance]
    type = CSV
    execute_on = 'INITIAL TIMESTEP_END'
    file_base = mass_balance_ad
  []
[]

[Debug]
  show_var_residual_norms = true
[]
