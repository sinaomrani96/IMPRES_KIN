[Mesh]
  coord_type = RZ
  rz_coord_axis = Y

  [left_region]
    type = GeneratedMeshGenerator
    dim = 2

    nx = 200
    # Two vertical elements place the layer interface exactly at y = 5 m.
    ny = 2

    xmin = 0.15
    xmax = 60000
    ymin = 0
    ymax = 10

    bias_x = 1.06
  []

  # Lower layer: y = 0-5 m.
  [lower_layer]
    type = SubdomainBoundingBoxGenerator
    input = left_region
    block_id = 1
    block_name = lower
    bottom_left = '0.15 0 0'
    top_right = '60000 5 0'
  []

  # Upper layer: y = 5-10 m.
  [upper_layer]
    type = SubdomainBoundingBoxGenerator
    input = lower_layer
    block_id = 2
    block_name = upper
    bottom_left = '0.15 5 0'
    top_right = '60000 10 0'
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
  [c_halite]
    order = CONSTANT
    family = MONOMIAL
  []
  [poro]
    order = CONSTANT
    family = MONOMIAL
  []
  [perme]
    order = CONSTANT
    family = MONOMIAL
  []
  [pc_curve]
    order = CONSTANT
    family = MONOMIAL
  []
  [relative_permeability_liquid]
    order = CONSTANT
    family = MONOMIAL
  []
  [relative_permeability_gas]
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
  [liquid_density]
    family = MONOMIAL
    order = CONSTANT
  []
  [evaporation_source_density]
    family = MONOMIAL
    order = CONSTANT
  []
  [cell_area_2d]
    family = MONOMIAL
    order = CONSTANT
  []
  [evaporation_rate_per_cell]
    family = MONOMIAL
    order = CONSTANT
  []
  [evaporated_mass_per_cell]
    family = MONOMIAL
    order = CONSTANT
    initial_condition = 0
  []
[]

[AuxKernels]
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
  [perme]
    type = PorousFlowPropertyAux
    variable = perme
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
  [pc_curve]
    type = PorousFlowPropertyAux
    variable = pc_curve
    property = capillary_pressure
    phase = 0
    execute_on = 'initial timestep_end'
  []
  [relative_permeability_liquid]
    type = PorousFlowPropertyAux
    variable = relative_permeability_liquid
    property = relperm
    phase = 0
    execute_on = 'initial timestep_end'
  []
  [relative_permeability_gas]
    type = PorousFlowPropertyAux
    variable = relative_permeability_gas
    property = relperm
    phase = 1
    execute_on = 'initial timestep_end'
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
  # Liquid density, kg/m3 liquid
  [liquid_density]
    type = PorousFlowPropertyAux
    variable = liquid_density
    property = density
    phase = 0
    execute_on = 'INITIAL TIMESTEP_END'
  []

  # Local evaporation source, kg water/(m3 bulk s)
  [evaporation_source_density]
    type = ParsedAux
    variable = evaporation_source_density
    coupled_variables = 'poro sat_liq liquid_density  yh2o'
    expression = 'poro * sat_liq * liquid_density
                  * 1e-3
                  * max(0.0021 - yh2o, 0)'
    execute_on = 'INITIAL TIMESTEP_END'
  []

  # Geometric 2-D element area, m2
  [cell_area_2d]
    type = VolumeAux
    variable = cell_area_2d
    execute_on = 'INITIAL TIMESTEP_END'
  []

  # Evaporation rate in each axisymmetric element, kg/s
  #
  # For RZ with rz_coord_axis = Y:
  # physical cell volume = 2*pi*x*cell_area_2d
  [evaporation_rate_per_cell]
    type = ParsedAux
    variable = evaporation_rate_per_cell
    use_xyzt = true
    coupled_variables = 'evaporation_source_density cell_area_2d'
    expression = 'evaporation_source_density
                  * cell_area_2d
                  * 6.283185307179586 * x'
    execute_on = 'INITIAL TIMESTEP_END'
  []

  # Time-integrated evaporated water in each element, kg
  [evaporated_mass_per_cell]
    type = VariableTimeIntegrationAux
    variable = evaporated_mass_per_cell
    variable_to_integrate = evaporation_rate_per_cell
    order = 1
    execute_on = TIMESTEP_END
  []
[]



[Variables]
  [pp_liq]
    initial_condition = 12e6
    # scaling = 1e3
  []
  [sat_gas]
    initial_condition = 0
    # scaling = 1e4
  []
  [yh2o]
    initial_condition = 0
    # scaling = 1e4
  []
  [xsalt]
    initial_condition = 0.15
    # scaling = 1e3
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
  #   bound_value = 0.0021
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
    type = PorousFlowAdvectiveFlux
    variable = pp_liq
    fluid_component = 2
  []
  # [diff0]
  #   type = PorousFlowDispersiveFlux
  #   variable = pp_liq
  #   fluid_component = 2
  #   disp_trans = '0.04 0.04'
  #   disp_long = '0 0'
  # []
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
  # [diff1]
  #   type = PorousFlowDispersiveFlux
  #   variable = sat_gas
  #   fluid_component = 3
  #   disp_trans = '0.04 0.04'
  #   disp_long = '0 0'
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
  # [diff3]
  #   type = PorousFlowDispersiveFlux
  #   variable = yh2o
  #   fluid_component = 0
  #   disp_trans = '0.04 0.04'
  #   disp_long = '0 0'
  # []
  # [evaporation]
  #   type = ImpresKinKineticWaterEvaporationThresholdCurrentPorosity
  #   variable = yh2o
  #   xnacl = xsalt
  #   rate_coefficient = 1
  #   minimum_gas_saturation = 1e-2
  #   gas_water_mass_fraction_limit = 0.0021
  #   liquid_phase = 0
  #   gas_phase = 1
  #   water_component = 0
  #   temperature_unit = Celsius
  # []

  # [evaporation_liquid_water_sink]
  #   type = ImpresKinKineticWaterEvaporationThresholdCurrentPorosity
  #   variable = pp_liq
  #   xnacl = xsalt
  #   rate_coefficient = 1
  #   minimum_gas_saturation = 1e-2
  #   gas_water_mass_fraction_limit = 0.0021
  #   liquid_phase = 0
  #   gas_phase = 1
  #   water_component = 0
  #   source_sign = -1
  #   temperature_unit = Celsius
  # []
# [evaporation]
#   type = ImpresKinKineticWaterEvaporationCurrentPorosity
#   variable = yh2o
#   xnacl = xsalt
#   rate_coefficient = 1e-1
#   minimum_gas_saturation = 1e-6
#   gas_water_mass_fraction_limit = 0.0021
#   liquid_phase = 0
#   gas_phase = 1
#   water_component = 0
#   co2_component = 3
#   temperature_unit = Celsius
# []

# [evaporation_liquid_water_sink]
#   type = ImpresKinKineticWaterEvaporationCurrentPorosity
#   variable = pp_liq
#   xnacl = xsalt
#   rate_coefficient = 1e-1
#   minimum_gas_saturation = 1e-6
#   gas_water_mass_fraction_limit = 0.0021
#   liquid_phase = 0
#   gas_phase = 1
#   water_component = 0
#   co2_component = 3
#   source_sign = -1
#   temperature_unit = Celsius
# []
    # 3. Old porosity and a smooth gas-saturation threshold.
  # [smooth_threshold_source]
  #   type = ImpresKinKineticWaterEvaporationSaturationThreshold
  #   variable = yh2o
  #   xnacl = xsalt
  #   rate_coefficient = 0.1
  #   gas_water_mass_fraction_limit = 0.0021
  #   liquid_phase = 0
  #   gas_phase = 1
  #   water_component = 0
  #   minimum_gas_saturation = 1e-6
  #   gas_saturation_transition_width = 1e-5
  #   source_sign = 1
  # []
  # [smooth_threshold_sink]
  #   type = ImpresKinKineticWaterEvaporationSaturationThreshold
  #   variable = pp_liq
  #   xnacl = xsalt
  #   rate_coefficient = 0.1
  #   gas_water_mass_fraction_limit = 0.0021
  #   liquid_phase = 0
  #   gas_phase = 1
  #   water_component = 0
  #   minimum_gas_saturation = 1e-6
  #   gas_saturation_transition_width = 1e-5
  #   source_sign = -1
  # []
  # 6. Current porosity and a hard gas switch, without a CO2 factor.
  # [gas_switch_source]
  #   type = ImpresKinKineticWaterEvaporationGasSwitch
  #   variable = yh2o
  #   xnacl = xsalt
  #   rate_coefficient = 1e-3
  #   gas_water_mass_fraction_limit = 0.0021
  #   liquid_phase = 0
  #   gas_phase = 1
  #   water_component = 0
  #   minimum_gas_saturation = 1e-2
  #   source_sign = 1
  # []
  # [gas_switch_sink]
  #   type = ImpresKinKineticWaterEvaporationGasSwitch
  #   variable = pp_liq
  #   xnacl = xsalt
  #   rate_coefficient = 1e-3
  #   gas_water_mass_fraction_limit = 0.0021
  #   liquid_phase = 0
  #   gas_phase = 1
  #   water_component = 0
  #   minimum_gas_saturation = 1e-2
  #   source_sign = -1
  # []
  [gas_switch_source]
    type = ImpresKinKineticWaterEvaporationLiquidCapacity
    minimum_gas_saturation = 1e-2
    gas_saturation_transition_width = 1e-2
    minimum_liquid_saturation = 0
    liquid_saturation_transition_width = 1e-2
    variable = yh2o
    xnacl = xsalt
    rate_coefficient = 1e-3
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    source_sign = 1
  []
  [gas_switch_sink]
    type = ImpresKinKineticWaterEvaporationLiquidCapacity
    minimum_gas_saturation = 1e-2
    gas_saturation_transition_width = 1e-2
    minimum_liquid_saturation = 0
    liquid_saturation_transition_width = 1e-2
    variable = pp_liq
    xnacl = xsalt
    rate_coefficient = 1e-3
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    source_sign = -1
  []
  [mass2]
    type = PorousFlowMassTimeDerivative
    variable = xsalt
    fluid_component = 1
  []
  [flux2]
    type = PorousFlowAdvectiveFlux
    variable = xsalt
    fluid_component = 1
  []
  # [diff2]
  #   type = PorousFlowDispersiveFlux
  #   variable = xsalt
  #   fluid_component = 1
  #   disp_trans = '0.04 0.04'
  #   disp_long = '0 0'
  # []
  # [salt_precipitation_sink]
  #   type = ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity
  #   variable = xsalt
  #   xnacl = xsalt
  #   rate_coefficient = 1e-3
  #   dissolution_rate_coefficient = 1e-1
  #   solid_salt = solid_salt
  #   mass_fraction_smoothing_width = 1e-5
  #   solid_salt_smoothing_width = 1e-6
  #   # current_porosity_solid_salt_derivative = -4.618937644341801e-4
  #   brine_fp = brine
  #   liquid_phase = 0
  #   temperature_unit = Celsius
  #   source_sign = -1
  # []
  [salt_precipitation_sink]
    type = ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity
    variable = xsalt
    xnacl = xsalt
    rate_coefficient = 1e-3
    dissolution_rate_coefficient = 1e-1
    solid_salt = solid_salt
    mass_fraction_smoothing_width = 1e-5
    solid_salt_smoothing_width = 1e-6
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
  # [salt_precipitation_source]
  #   type = ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity
  #   variable = solid_salt
  #   xnacl = xsalt
  #   rate_coefficient = 1e-3
  #   dissolution_rate_coefficient = 1e-1
  #   solid_salt = solid_salt
  #   mass_fraction_smoothing_width = 1e-5
  #   solid_salt_smoothing_width = 1e-6
  #   # current_porosity_solid_salt_derivative = -4.618937644341801e-4
  #   brine_fp = brine
  #   liquid_phase = 0
  #   temperature_unit = Celsius
  #   source_sign = 1
  # []
  [salt_precipitation_source]
    type = ImpresKinKineticSaltPrecipitationSmoothCoupledPorosity
    variable = solid_salt
    xnacl = xsalt
    rate_coefficient = 1e-3
    dissolution_rate_coefficient = 1e-1
    solid_salt = solid_salt
    mass_fraction_smoothing_width = 1e-5
    solid_salt_smoothing_width = 1e-6
    brine_fp = brine
    liquid_phase = 0
    temperature_unit = Celsius
    source_sign = 1
  []
[]

[UserObjects]
  [dictator]
    type = PorousFlowDictator
    porous_flow_vars = 'pp_liq sat_gas yh2o xsalt solid_salt'
    number_fluid_phases = 2
    number_fluid_components = 4
  []
  # [pc]
  #   type = PorousFlowCapillaryPressureConst
  #   pc = 0
  #   # sat_lr = 0.2
  # []
  [pc1]
    type = ImpresKinCapillaryPressureBCLeverettJ

    lambda = 0.7
    pe = 1e3
    sat_lr = 0.3
    pc_max = 1e6

    interfacial_tension_zero = 0.06
    interfacial_tension = 0.060

    porosity_zero = 0.12
    perm_zero = 1e-14
    porosity = PorousFlow_porosity_qp
    perm = PorousFlow_permeability_qp
    block = 1
  []
  [pc2]
    type = ImpresKinCapillaryPressureBCLeverettJ

    lambda = 0.7
    pe = 1e3
    sat_lr = 0.3
    pc_max = 1e6

    interfacial_tension_zero = 0.06
    interfacial_tension = 0.060

    porosity_zero = 0.12
    perm_zero = 1e-12
    porosity = PorousFlow_porosity_qp
    perm = PorousFlow_permeability_qp
    block = 2
  []
  # [pc]
  #   type = PorousFlowCapillaryPressureBC
  #   pe = 1e3
  #   lambda = 0.7
  #   pc_max = 1e6
  #   sat_lr = 0.23
  # []
  # [pc]
  #   type = PorousFlowCapillaryPressureBC
  #   lambda = 0.7
  #   pe = 1e4
  # []
  [fs1]
    type = ImpresKinBrineCO2
    brine_fp = brine
    co2_fp = co2
    capillary_pressure = pc1
  []
  [fs2]
    type = ImpresKinBrineCO2
    brine_fp = brine
    co2_fp = co2
    capillary_pressure = pc2
  []
  # [fs]
  #   type = ImpresKinBrineCO2
  #   brine_fp = brine
  #   co2_fp = co2
  #   capillary_pressure = pc
  # []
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
  # Fluid/state materials are shared by both layers.
  [temperature]
    type = PorousFlowTemperature
    temperature = 50
    block = 'lower upper'
  []
  [ps1]
    type = PorousFlow2PhasePS
    phase0_porepressure = pp_liq
    phase1_saturation = sat_gas
    capillary_pressure = pc1
    block = 'lower'
  []
  [ps2]
    type = PorousFlow2PhasePS
    phase0_porepressure = pp_liq
    phase1_saturation = sat_gas
    capillary_pressure = pc2
    block = 'upper'
  []
  # [ps]
  #   type = PorousFlow2PhasePS
  #   phase0_porepressure = pp_liq
  #   phase1_saturation = sat_gas
  #   capillary_pressure = pc
  #   block = 'lower upper'
  # []
  [massfrac1]
    type = ImpresKinEvaporationMassFraction
    xnacl = xsalt
    yh2o = yh2o
    liquid_phase = 0
    gas_phase = 1
    salt_component = 1
    liquid_water_component = 2
    gas_water_component = 0
    liquid_co2_component = 3
    gas_co2_component = 3
    block = 'lower'
  []
  [massfrac2]
    type = ImpresKinEvaporationMassFraction
    xnacl = xsalt
    yh2o = yh2o
    liquid_phase = 0
    gas_phase = 1
    salt_component = 1
    liquid_water_component = 2
    gas_water_component = 0
    liquid_co2_component = 3
    gas_co2_component = 3
    block = 'upper'
  []
  # [massfrac]
  #   type = ImpresKinEvaporationMassFraction
  #   xnacl = xsalt
  #   yh2o = yh2o
  #   liquid_phase = 0
  #   gas_phase = 1
  #   salt_component = 1
  #   liquid_water_component = 2
  #   gas_water_component = 0
  #   liquid_co2_component = 3
  #   gas_co2_component = 3
  #   block = 'lower upper'
  # []
  [brine]
    type = PorousFlowBrine
    compute_enthalpy = false
    compute_internal_energy = false
    xnacl = xsalt
    phase = 0
    block = 'lower upper'
  []
  [co2]
    type = PorousFlowSingleComponentFluid
    compute_enthalpy = false
    compute_internal_energy = false
    fp = co2
    phase = 1
    block = 'lower upper'
  []
  [kinetic_halite_qp1]
    type = ImpresKinKineticHaliteVolumeFraction
    solid_salt = solid_salt
    halite_density = 2165
    at_nodes = false
    block = 'lower'
  []
  [kinetic_halite_nodal1]
    type = ImpresKinKineticHaliteVolumeFraction
    solid_salt = solid_salt
    halite_density = 2165
    at_nodes = true
    block = 'lower'
  []
  [kinetic_halite_qp2]
    type = ImpresKinKineticHaliteVolumeFraction
    solid_salt = solid_salt
    halite_density = 2165
    at_nodes = false
    block = 'upper'
  []
  [kinetic_halite_nodal2]
    type = ImpresKinKineticHaliteVolumeFraction
    solid_salt = solid_salt
    halite_density = 2165
    at_nodes = true
    block = 'upper'
  []
  # [kinetic_halite_qp]
  #   type = ImpresKinKineticHaliteVolumeFraction
  #   solid_salt = solid_salt
  #   halite_density = 2165
  #   at_nodes = false
  #   block = 'lower upper'
  # []
  # [kinetic_halite_nodal]
  #   type = ImpresKinKineticHaliteVolumeFraction
  #   solid_salt = solid_salt
  #   halite_density = 2165
  #   at_nodes = true
  #   block = 'lower upper'
  # []
  # Layer-specific rock properties. The current values are copied into both
  # layers; change either copy independently when the layer data are available.
  [porosity_lower]
    type = ImpresKinPorosityCurrentKineticHalite
    porosity_zero = 0.12
    solid_salt = solid_salt
    halite_density = 2165
    chemical_equilibrium = true
    equilibrium_mineral = kinetic_halite_volume_fraction
    porosity_min = 1e-4
    block = lower
  []
  [porosity_upper]
    type = ImpresKinPorosityCurrentKineticHalite
    porosity_zero = 0.12
    solid_salt = solid_salt
    halite_density = 2165
    chemical_equilibrium = true
    equilibrium_mineral = kinetic_halite_volume_fraction
    porosity_min = 1e-4
    block = upper
  []

  [permeability_lower]
    type = ImpresKinPermeabilityKozenyCarmanPorosityZero
    porosity_zero = 0.12
    A = 1e-14
    m = 3
    k_anisotropy = '1 0 0  0 0.1 0  0 0 1'
    block = lower
  []
  [permeability_upper]
    type = ImpresKinPermeabilityKozenyCarmanPorosityZero
    porosity_zero = 0.12
    A = 1e-12
    m = 3
    k_anisotropy = '1 0 0  0 0.1 0  0 0 1'
    block = upper
  []

  [relperm_water_lower]
    type = PorousFlowRelativePermeabilityBC
    phase = 0
    s_res = 0.23
    sum_s_res = 0.23
    lambda = 1.2
    block = lower
  []
  [relperm_water_upper]
    type = PorousFlowRelativePermeabilityBC
    phase = 0
    s_res = 0.23
    sum_s_res = 0.23
    lambda = 1.2
    block = upper
  []

  [relperm_gas_lower]
    type = PorousFlowRelativePermeabilityBC
    phase = 1
    s_res = 0.0
    sum_s_res = 0.23
    nw_phase = true
    lambda = 2
    block = lower
  []
  [relperm_gas_upper]
    type = PorousFlowRelativePermeabilityBC
    phase = 1
    s_res = 0.0
    sum_s_res = 0.23
    nw_phase = true
    lambda = 2
    block = upper
  []

  # [diff]
  #   # Distinct coefficients. Order is component 0 in phase 0, component 1 in
  #   # phase 0, component 0 in phase 1, component 1 in phase 1:
  #   #   phase 0 -> '1e-2 2e-2', phase 1 -> '5e-2 1e-1'
  #   type = PorousFlowDiffusivityConst
  #   diffusion_coeff = '1e-9 1e-9 1e-9 1e-9 1e-9 1e-9 1e-9 1e-9'
  #   tortuosity = '1 1'
  #   block = 'lower upper'
  # []
[]

[DiracKernels]
  [pls]
    type = PorousFlowPolyLineSink
    fluid_phase = 1
    point_file = ex01.bh_lower
    variable = sat_gas
    p_or_t_vals = '-1E9 1E9'
    fluxes = '-7.5e-2 -7.5e-2'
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
    variable = pp_liq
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
  active = preferredn
  [preferredn]
  type = SMP
  full = true
  petsc_options_iname = '-pc_type -sub_pc_factor_shift_type -pc_factor_mat_solver_package -snes_type -pc_factor_shift_type -snes_linesearch_type -snes_linesearch_max_it -snes_linesearch_minlambda'
  petsc_options_value = 'lu NONZERO mumps vinewtonssls nonzero bt 20 1e-12'
  []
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
  [preferred2]
    type = SMP
    full = true
    petsc_options_iname = '-pc_type -pc_factor_mat_solver_package -pc_factor_shift_type -pc_factor_shift_amount -snes_type -snes_linesearch_type'
    petsc_options_value = 'lu mumps NONZERO 1e-10 vinewtonssls l2'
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
  end_time = 1.24416e+07
  nl_abs_tol = 1e-6
  nl_rel_tol = 1e-6
  nl_max_its = 30
  petsc_options = '-snes_converged_reason -ksp_converged_reason -snes_linesearch_monitor'  # automatic_scaling  = true
  # dtmax = 2.5e4
  # nl_max_its = 20
  l_max_its = 1000
  # nl_abs_tol = 5e-6
  dtmax = 1e3 # cap on the step.  The local-equilibrium path is robust enough
  # line_search = basic
  [TimeStepper]
    type = IterationAdaptiveDT
    dt = 1
    growth_factor = 1.1
    cutback_factor = 0.5
    optimal_iterations = 8
    iteration_window = 2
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
  [p_well]
    type = PointValue
    point = '60000 0 0'
    variable = pp_liq
    execute_on = 'initial timestep_begin' # lagged feedback for injection_rate
  []
  # Stored fluid masses, kg
  [mass_gas_water]
    type = PorousFlowFluidMass
    fluid_component = 0
    phase = 1
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [mass_dissolved_salt]
    type = PorousFlowFluidMass
    fluid_component = 1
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

  [right_bc_signed_rate]
    type = FunctionSideIntegral
    boundary = right
    function = injection_rate
    execute_on = TIMESTEP_END
  []
  [right_bc_signed_mass]
    type = TimeIntegratedPostprocessor
    value = right_bc_signed_rate
    time_integration_scheme = implicit-euler
    execute_on = TIMESTEP_END
  []

  [water_balance_error]
    type = ParsedPostprocessor
    pp_names = 'delta_water right_bc_signed_mass'
    expression = 'delta_water - right_bc_signed_mass'
  []

  [overall_mass_balance_error]
    type = ParsedPostprocessor
    pp_names = 'water_balance_error salt_balance_error co2_balance_error'
    expression = 'water_balance_error + salt_balance_error + co2_balance_error'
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
  [dt_used]
    type = TimestepSize
  []
  [nonlinear_iterations]
    type = NumNonlinearIterations
  []
  [linear_iterations]
    type = NumLinearIterations
  []

  [min_pp_liq]
    type = NodalExtremeValue
    variable = pp_liq
    value_type = min
  []
  [max_pp_liq]
    type = NodalExtremeValue
    variable = pp_liq
  []
  [min_sat_gas]
    type = NodalExtremeValue
    variable = sat_gas
    value_type = min
  []
  [min_xsalt]
    type = NodalExtremeValue
    variable = xsalt
    value_type = min
  []
  [max_xsalt]
    type = NodalExtremeValue
    variable = xsalt
  []
  [min_solid_salt]
    type = NodalExtremeValue
    variable = solid_salt
    value_type = min
  []
  [max_solid_salt]
    type = NodalExtremeValue
    variable = solid_salt
  []

  [min_pp_gas]
    type = ElementExtremeValue
    variable = pp_gas
    value_type = min
  []
  [max_pp_gas]
    type = ElementExtremeValue
    variable = pp_gas
  []
  [min_sat_liq]
    type = ElementExtremeValue
    variable = sat_liq
    value_type = min
  []
  [min_poro]
    type = ElementExtremeValue
    variable = poro
    value_type = min
  []
  [max_poro]
    type = ElementExtremeValue
    variable = poro
  []
  [min_perme]
    type = ElementExtremeValue
    variable = perme
    value_type = min
  []
  [max_c_halite]
    type = ElementExtremeValue
    variable = c_halite
  []
  [max_pc_curve]
    type = ElementExtremeValue
    variable = pc_curve
  []
  [max_darcy_abs]
    type = ElementExtremeValue
    variable = darcy_x
    value_type = max_abs
  []
  [max_evaporation_source_density]
    type = ElementExtremeValue
    variable = evaporation_source_density
  []
  [evaporation_rate_total]
    type = ElementIntegralVariablePostprocessor
    variable = evaporation_source_density
  []
  # This differs from p_well, which is intentionally lagged to TIMESTEP_BEGIN
  [p_well_current]
    type = PointValue
    point = '60000 0 0'
    variable = pp_liq
    execute_on = TIMESTEP_END
  []
  # Positive values mean physical headroom remains.
  # Zero means a bound/floor has become active; negative means a violation.
  [halite_mass_headroom]
    type = ParsedPostprocessor
    pp_names = max_solid_salt
    expression = '259.8 - max_solid_salt'
  []
  [porosity_floor_headroom]
    type = ParsedPostprocessor
    pp_names = min_poro
    expression = 'min_poro - 1e-4'
  []
  [gas_saturation_headroom]
    type = ParsedPostprocessor
    pp_names = max_sat_gas
    expression = '0.77 - max_sat_gas'
  []
  [yh2o_headroom]
    type = ParsedPostprocessor
    pp_names = max_yh2o
    expression = '0.0021 - max_yh2o'
  []
[]

[Outputs]
  print_linear_residuals = true
  perf_graph = true
  console = true
  checkpoint = false
  [spatial]
    type = CSV
    sync_only = true
    sync_times = '4.32e4 8.64e4 2.16e5 4.32e5 8.64e5 1.296e6 1.728e6 2.16e6 4.32e6 8.64e6 1.296e7 1.728e7 2.16e7 4.32e7 4.6656e7 5.4432e7 6.2208e+07 9.3312e7 1.24416e8 1.5552e8 1.86624e8 2.17728e8 2.48832e8 2.79936e8 3.1104e+08'
  []
  [exodus]
    type = Exodus
    sync_times = '1 2000 20000 17280 518400 1555200 3110400 6220800 7776000 9331200 10886400 12441600 18662400 24883200 31104000 37324800 43545600 49766400 55987200 62208000'
    sync_only = true
  []
  [mass_balance]
    type = CSV
    execute_on = 'INITIAL TIMESTEP_END'
    file_base = mass_balance
  []
[]

[Debug]
  show_var_residual_norms = true
  # show_top_residuals = 5
[]
