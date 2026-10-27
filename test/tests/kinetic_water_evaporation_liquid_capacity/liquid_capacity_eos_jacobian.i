[Mesh]
  type = GeneratedMesh
  dim = 1
  nx = 2
[]

[GlobalParams]
  PorousFlowDictator = dictator
  temperature_unit = Celsius
[]

[Variables]
  [pp_liq]
    scaling = 1e-7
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
    min = 1.1e7
    max = 1.3e7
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
    type = Reaction
    variable = pp_liq
  []
  [mass1]
    type = Reaction
    variable = sat_gas
  []
  [mass2]
    type = Reaction
    variable = yh2o
  []
  [mass3]
    type = Reaction
    variable = xsalt
  []
  [evaporation]
    type = ImpresKinKineticWaterEvaporationLiquidCapacity
    variable = yh2o
    xnacl = xsalt
    rate_coefficient = 1
    fluid_state = fs
    minimum_gas_saturation = 0
    gas_saturation_transition_width = 1e-6
    minimum_liquid_saturation = 0
    liquid_saturation_transition_width = 1e-6
    liquid_phase = 0
    gas_phase = 1
    water_component = 1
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
  [fs]
    type = ImpresKinBrineCO2
    brine_fp = brine_fp
    co2_fp = co2_fp
    capillary_pressure = pc
  []
[]

[FluidProperties]
  [co2_fp]
    type = CO2FluidProperties
  []
  [water_fp]
    type = Water97FluidProperties
  []
  [brine_fp]
    type = BrineFluidProperties
    water_fp = water_fp
  []
[]

[Materials]
  [temperature]
    type = PorousFlowTemperature
    temperature = 50
    at_nodes = true
  []
  [ps]
    type = PorousFlow2PhasePS
    phase0_porepressure = pp_liq
    phase1_saturation = sat_gas
    capillary_pressure = pc
    at_nodes = true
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
    at_nodes = true
  []
  [brine]
    type = PorousFlowBrine
    compute_enthalpy = false
    compute_internal_energy = false
    xnacl = xsalt
    phase = 0
    at_nodes = true
  []
  [co2]
    type = PorousFlowSingleComponentFluid
    compute_enthalpy = false
    compute_internal_energy = false
    fp = co2_fp
    phase = 1
    at_nodes = true
  []
  [porosity]
    type = PorousFlowPorosityConst
    porosity = 0.12
    at_nodes = true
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

[Outputs]
  exodus = false
[]
