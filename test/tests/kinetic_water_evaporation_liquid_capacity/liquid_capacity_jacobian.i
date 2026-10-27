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
  []
  [sat_gas]
  []
  [yh2o]
  []
  [xsalt]
  []
[]

[ICs]
  [pp_liq]
    type = RandomIC
    variable = pp_liq
    min = 1
    max = 2
    seed = 1
  []
  [sat_gas]
    type = RandomIC
    variable = sat_gas
    min = 0.2
    max = 0.4
    seed = 2
  []
  [yh2o]
    type = RandomIC
    variable = yh2o
    min = 1e-3
    max = 3e-3
    seed = 3
  []
  [xsalt]
    type = RandomIC
    variable = xsalt
    min = 0.1
    max = 0.2
    seed = 4
  []
[]

[Kernels]
  [mass0]
    type = PorousFlowMassTimeDerivative
    variable = pp_liq
    fluid_component = 2
  []
  [mass1]
    type = PorousFlowMassTimeDerivative
    variable = sat_gas
    fluid_component = 3
  []
  [mass2]
    type = PorousFlowMassTimeDerivative
    variable = yh2o
    fluid_component = 1
  []
  [mass3]
    type = PorousFlowMassTimeDerivative
    variable = xsalt
    fluid_component = 0
  []
  [evaporation]
    type = ImpresKinKineticWaterEvaporationLiquidCapacity
    variable = yh2o
    xnacl = xsalt
    rate_coefficient = 1
    gas_water_mass_fraction_limit = 0.0021
    minimum_gas_saturation = 0
    gas_saturation_transition_width = 1e-6
    minimum_liquid_saturation = 0
    liquid_saturation_transition_width = 1e-6
    liquid_phase = 0
    gas_phase = 1
    water_component = 1
  []
  [liquid_water_transfer]
    type = ImpresKinKineticWaterEvaporationLiquidCapacity
    variable = pp_liq
    xnacl = xsalt
    rate_coefficient = 1
    gas_water_mass_fraction_limit = 0.0021
    minimum_gas_saturation = 0
    gas_saturation_transition_width = 1e-6
    minimum_liquid_saturation = 0
    liquid_saturation_transition_width = 1e-6
    liquid_phase = 0
    gas_phase = 1
    water_component = 1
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
  [ps]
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
    salt_component = 0
    liquid_water_component = 2
    gas_water_component = 1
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
  [check]
    type = SMP
    full = true
    petsc_options_iname = '-snes_type'
    petsc_options_value = 'test'
  []
[]

[Executioner]
  type = Transient
  solve_type = NEWTON
  dt = 1
  num_steps = 1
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
  exodus = false
[]
