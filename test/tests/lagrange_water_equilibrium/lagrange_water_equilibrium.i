# Tests instantaneous water equilibrium using a solved transfer-rate multiplier.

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
  [water_transfer_rate]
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
    min = 5e-4
    max = 1e-3
    seed = 3
  []
[]

[Kernels]
  [liquid_water_mass]
    type = PorousFlowMassTimeDerivative
    variable = pp_liq
    fluid_component = 2
  []
  [liquid_water_sink]
    type = ImpresKinLagrangeWaterTransfer
    variable = pp_liq
    transfer_rate = water_transfer_rate
    source_sign = -1
  []

  [gas_co2_mass]
    type = PorousFlowMassTimeDerivative
    variable = sat_gas
    fluid_component = 3
  []

  [gas_water_mass]
    type = PorousFlowMassTimeDerivative
    variable = yh2o
    fluid_component = 1
  []
  [gas_water_source]
    type = ImpresKinLagrangeWaterTransfer
    variable = yh2o
    transfer_rate = water_transfer_rate
    source_sign = 1
  []

  [inactive_gas_water_constraint]
    type = ImpresKinInactiveGasWaterConstraint
    variable = yh2o
    gas_water_mass_fraction_limit = 0.0021
    minimum_gas_saturation = 0.1
    gas_phase = 1
    water_component = 1
  []

  [water_equilibrium]
    type = ImpresKinLagrangeWaterEquilibrium
    variable = water_transfer_rate
    gas_water_mass_fraction_limit = 0.0021
    minimum_gas_saturation = 0.1
    gas_phase = 1
    water_component = 1
  []
[]

[UserObjects]
  [dictator]
    type = PorousFlowDictator
    porous_flow_vars = 'pp_liq sat_gas yh2o'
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
    xnacl = 0.1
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
    type = PorousFlowPorosityConst
    porosity = 0.12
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
  [liquid_water]
    type = PorousFlowFluidMass
    fluid_component = 2
    phase = 0
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [gas_water]
    type = PorousFlowFluidMass
    fluid_component = 1
    phase = 1
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [total_water]
    type = ParsedPostprocessor
    pp_names = 'liquid_water gas_water'
    expression = 'liquid_water + gas_water'
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [delta_total_water]
    type = ChangeOverTimePostprocessor
    postprocessor = total_water
    change_with_respect_to_initial = true
    execute_on = 'INITIAL TIMESTEP_END'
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
  [min_sat_gas]
    type = NodalExtremeValue
    variable = sat_gas
    value_type = min
  []
  [max_sat_gas]
    type = NodalExtremeValue
    variable = sat_gas
  []
  [max_transfer_rate]
    type = NodalExtremeValue
    variable = water_transfer_rate
  []
[]

[Outputs]
  exodus = false
[]
