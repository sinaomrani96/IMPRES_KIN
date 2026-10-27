# Selectable demonstration of all six kinetic water-evaporation kernels.
#
# Exactly one conservative source/sink pair is active. To try another model,
# edit the active list in [Kernels]. Do not activate multiple evaporation
# pairs unless their combined rate is intentional.

[Mesh]
  type = GeneratedMesh
  dim = 1
  nx = 2
[]

[GlobalParams]
  PorousFlowDictator = dictator
[]

[Variables]
  [pp_liq]
    initial_condition = 1.5
  []
  [sat_gas]
    initial_condition = 0.2
  []
  [yh2o]
    initial_condition = 0.001
  []
  [xsalt]
    initial_condition = 0.15
  []
[]

[Kernels]
  # Keep the mass kernels and exactly one evaporation pair active.
  active = 'mass_liquid_water mass_co2 mass_gas_water mass_salt
            gas_capacity_source gas_capacity_sink'

  [mass_liquid_water]
    type = PorousFlowMassTimeDerivative
    variable = pp_liq
    fluid_component = 2
  []
  [mass_co2]
    type = PorousFlowMassTimeDerivative
    variable = sat_gas
    fluid_component = 3
  []
  [mass_gas_water]
    type = PorousFlowMassTimeDerivative
    variable = yh2o
    fluid_component = 0
  []
  [mass_salt]
    type = PorousFlowMassTimeDerivative
    variable = xsalt
    fluid_component = 1
  []

  # 1. Old porosity, liquid storage, gas and CO2 presence factors.
  [base_source]
    type = ImpresKinKineticWaterEvaporation
    variable = yh2o
    xnacl = xsalt
    rate_coefficient = 0.1
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    co2_component = 3
    minimum_gas_saturation = 1e-6
    minimum_gas_co2_mass_fraction = 0
    source_sign = 1
  []
  [base_sink]
    type = ImpresKinKineticWaterEvaporation
    variable = pp_liq
    xnacl = xsalt
    rate_coefficient = 0.1
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    co2_component = 3
    minimum_gas_saturation = 1e-6
    minimum_gas_co2_mass_fraction = 0
    source_sign = -1
  []

  # 2. Current porosity with gas and CO2 presence factors.
  [current_porosity_source]
    type = ImpresKinKineticWaterEvaporationCurrentPorosity
    variable = yh2o
    xnacl = xsalt
    rate_coefficient = 0.1
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    co2_component = 3
    minimum_gas_saturation = 1e-6
    minimum_gas_co2_mass_fraction = 0
    source_sign = 1
  []
  [current_porosity_sink]
    type = ImpresKinKineticWaterEvaporationCurrentPorosity
    variable = pp_liq
    xnacl = xsalt
    rate_coefficient = 0.1
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    co2_component = 3
    minimum_gas_saturation = 1e-6
    minimum_gas_co2_mass_fraction = 0
    source_sign = -1
  []

  # 3. Old porosity and a smooth gas-saturation threshold.
  [smooth_threshold_source]
    type = ImpresKinKineticWaterEvaporationSaturationThreshold
    variable = yh2o
    xnacl = xsalt
    rate_coefficient = 0.1
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    minimum_gas_saturation = 1e-6
    gas_saturation_transition_width = 1e-5
    source_sign = 1
  []
  [smooth_threshold_sink]
    type = ImpresKinKineticWaterEvaporationSaturationThreshold
    variable = pp_liq
    xnacl = xsalt
    rate_coefficient = 0.1
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    minimum_gas_saturation = 1e-6
    gas_saturation_transition_width = 1e-5
    source_sign = -1
  []

  # 4. Current porosity and a hard gas-saturation threshold.
  [hard_threshold_source]
    type = ImpresKinKineticWaterEvaporationThresholdCurrentPorosity
    variable = yh2o
    xnacl = xsalt
    rate_coefficient = 0.1
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    minimum_gas_saturation = 1e-6
    source_sign = 1
  []
  [hard_threshold_sink]
    type = ImpresKinKineticWaterEvaporationThresholdCurrentPorosity
    variable = pp_liq
    xnacl = xsalt
    rate_coefficient = 0.1
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    minimum_gas_saturation = 1e-6
    source_sign = -1
  []

  # 5. Current porosity, gas storage, smooth gas/liquid availability.
  [gas_capacity_source]
    type = ImpresKinKineticWaterEvaporationGasCapacity
    variable = yh2o
    xnacl = xsalt
    rate_coefficient = 0.1
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    minimum_gas_saturation = 1e-6
    gas_saturation_transition_width = 1e-5
    minimum_liquid_saturation = 1e-6
    liquid_saturation_transition_width = 1e-5
    source_sign = 1
  []
  [gas_capacity_sink]
    type = ImpresKinKineticWaterEvaporationGasCapacity
    variable = pp_liq
    xnacl = xsalt
    rate_coefficient = 0.1
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    minimum_gas_saturation = 1e-6
    gas_saturation_transition_width = 1e-5
    minimum_liquid_saturation = 1e-6
    liquid_saturation_transition_width = 1e-5
    source_sign = -1
  []

  # 6. Current porosity and a hard gas switch, without a CO2 factor.
  [gas_switch_source]
    type = ImpresKinKineticWaterEvaporationGasSwitch
    variable = yh2o
    xnacl = xsalt
    rate_coefficient = 0.1
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    minimum_gas_saturation = 1e-6
    source_sign = 1
  []
  [gas_switch_sink]
    type = ImpresKinKineticWaterEvaporationGasSwitch
    variable = pp_liq
    xnacl = xsalt
    rate_coefficient = 0.1
    gas_water_mass_fraction_limit = 0.0021
    liquid_phase = 0
    gas_phase = 1
    water_component = 0
    minimum_gas_saturation = 1e-6
    source_sign = -1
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
    type = PorousFlowCapillaryPressureConst
    pc = 0
  []
[]

[FluidProperties]
  [liquid]
    type = SimpleFluidProperties
    density0 = 1000
    bulk_modulus = 10
    thermal_expansion = 0
  []
  [gas]
    type = SimpleFluidProperties
    density0 = 100
    bulk_modulus = 20
    thermal_expansion = 0
  []
[]

[Materials]
  [temperature]
    type = PorousFlowTemperature
    temperature = 20
  []
  [pressure_saturation]
    type = PorousFlow2PhasePS
    phase0_porepressure = pp_liq
    phase1_saturation = sat_gas
    capillary_pressure = pc
  []
  [mass_fraction]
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
  []
  [liquid]
    type = PorousFlowSingleComponentFluid
    fp = liquid
    phase = 0
    compute_enthalpy = false
    compute_internal_energy = false
  []
  [gas]
    type = PorousFlowSingleComponentFluid
    fp = gas
    phase = 1
    compute_enthalpy = false
    compute_internal_energy = false
  []
  [effective_pressure]
    type = PorousFlowEffectiveFluidPressure
  []
  [porosity]
    type = PorousFlowPorosity
    porosity_zero = 0.12
    fluid = true
    biot_coefficient = 0.5
    solid_bulk = 10
  []
[]

[Preconditioning]
  [full]
    type = SMP
    full = true
  []
[]

[Executioner]
  type = Transient
  solve_type = NEWTON
  dt = 0.1
  num_steps = 5
[]

[Postprocessors]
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
  csv = true
  exodus = false
[]
