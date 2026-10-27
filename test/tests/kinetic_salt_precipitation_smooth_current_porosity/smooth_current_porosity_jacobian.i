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
  [solid_salt]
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
  [xsalt]
    type = RandomIC
    variable = xsalt
    min = 0.245
    max = 0.255
    seed = 4
  []
  [solid_salt]
    type = RandomIC
    variable = solid_salt
    min = 2e-4
    max = 8e-4
    seed = 5
  []
[]

[Kernels]
  [mass0]
    type = TimeDerivative
    variable = pp_liq
  []
  [mass1]
    type = TimeDerivative
    variable = sat_gas
  []
  [mass2]
    type = TimeDerivative
    variable = yh2o
  []
  [mass3]
    type = TimeDerivative
    variable = xsalt
  []
  [solid_dt]
    type = ImpresKinKineticPrecipitateMassTimeDerivative
    variable = solid_salt
  []
  [salt_sink]
    type = ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity
    variable = xsalt
    xnacl = xsalt
    solid_salt = solid_salt
    rate_coefficient = 0.1
    dissolution_rate_coefficient = 0.1
    solubility = 0.25
    mass_fraction_smoothing_width = 0.01
    solid_salt_smoothing_width = 1e-3
    current_porosity_solid_salt_derivative = -0.0004618937644341801
    source_sign = -1
  []
  [solid_source]
    type = ImpresKinKineticSaltPrecipitationSmoothCurrentPorosity
    variable = solid_salt
    xnacl = xsalt
    solid_salt = solid_salt
    rate_coefficient = 0.1
    dissolution_rate_coefficient = 0.1
    solubility = 0.25
    mass_fraction_smoothing_width = 0.01
    solid_salt_smoothing_width = 1e-3
    current_porosity_solid_salt_derivative = -0.0004618937644341801
    source_sign = 1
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
  [liquid]
    type = PorousFlowSingleComponentFluid
    fp = liquid
    phase = 0
    compute_enthalpy = false
    compute_internal_energy = false
    at_nodes = true
  []
  [gas]
    type = PorousFlowSingleComponentFluid
    fp = gas
    phase = 1
    compute_enthalpy = false
    compute_internal_energy = false
    at_nodes = true
  []
  [effective_pressure]
    type = PorousFlowEffectiveFluidPressure
    at_nodes = true
  []
  [kinetic_halite_qp]
    type = ImpresKinKineticHaliteVolumeFraction
    solid_salt = solid_salt
    halite_density = 2165
    at_nodes = false
  []
  [kinetic_halite_nodal]
    type = ImpresKinKineticHaliteVolumeFraction
    solid_salt = solid_salt
    halite_density = 2165
    at_nodes = true
  []
  [porosity]
    type = ImpresKinPorosityCurrentMineral
    porosity_zero = 0.12
    fluid = true
    biot_coefficient = 0.5
    solid_bulk = 10
    chemical_equilibrium = true
    equilibrium_mineral = kinetic_halite_volume_fraction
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
