# Tests conservative one-timestep equilibrium transfer between dissolved and solid salt.

[Mesh]
  type = GeneratedMesh
  dim = 1
  nx = 2
[]

[GlobalParams]
  PorousFlowDictator = dictator
[]

[Variables]
  [pp]
  []
  [xnacl]
  []
  [solid_salt]
  []
[]

[ICs]
  [pp]
    type = ConstantIC
    variable = pp
    value = 1
  []
  [xnacl]
    type = ConstantIC
    variable = xnacl
    value = 0.30
  []
  [solid_salt]
    type = ConstantIC
    variable = solid_salt
    value = 0
  []
[]

[Kernels]
  [pp_dt]
    type = TimeDerivative
    variable = pp
  []
  [dissolved_salt_dt]
    type = PorousFlowMassTimeDerivative
    variable = xnacl
    fluid_component = 0
  []
  [dissolved_salt_transfer]
    type = ImpresKinEquilibriumSaltPrecipitation
    variable = xnacl
    xnacl = xnacl
    solid_salt = solid_salt
    solubility = 0.25
    source_sign = -1
  []
  [solid_salt_dt]
    type = ImpresKinKineticPrecipitateMassTimeDerivative
    variable = solid_salt
  []
  [solid_salt_transfer]
    type = ImpresKinEquilibriumSaltPrecipitation
    variable = solid_salt
    xnacl = xnacl
    solid_salt = solid_salt
    solubility = 0.25
    source_sign = 1
  []
[]

[UserObjects]
  [dictator]
    type = PorousFlowDictator
    porous_flow_vars = 'pp xnacl'
    number_fluid_phases = 1
    number_fluid_components = 2
  []
  [pc]
    type = PorousFlowCapillaryPressureVG
    m = 0.5
    alpha = 1
  []
[]

[FluidProperties]
  [liquid]
    type = SimpleFluidProperties
    density0 = 1000
    bulk_modulus = 1e30
    thermal_expansion = 0
  []
[]

[Materials]
  [temperature]
    type = PorousFlowTemperature
    temperature = 20
  []
  [pressure_saturation]
    type = PorousFlow1PhaseP
    porepressure = pp
    capillary_pressure = pc
  []
  [mass_fraction]
    type = PorousFlowMassFraction
    mass_fraction_vars = xnacl
  []
  [liquid]
    type = PorousFlowSingleComponentFluid
    fp = liquid
    phase = 0
    compute_enthalpy = false
    compute_internal_energy = false
  []
  [porosity]
    type = PorousFlowPorosityConst
    porosity = 0.1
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
  [dissolved_salt]
    type = PorousFlowFluidMass
    fluid_component = 0
    phase = 0
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [solid_salt_mass]
    type = ElementIntegralVariablePostprocessor
    variable = solid_salt
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [total_salt]
    type = ParsedPostprocessor
    pp_names = 'dissolved_salt solid_salt_mass'
    expression = 'dissolved_salt + solid_salt_mass'
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [delta_total_salt]
    type = ChangeOverTimePostprocessor
    postprocessor = total_salt
    change_with_respect_to_initial = true
    execute_on = 'INITIAL TIMESTEP_END'
  []
  [min_xnacl]
    type = NodalExtremeValue
    variable = xnacl
    value_type = min
  []
  [max_xnacl]
    type = NodalExtremeValue
    variable = xnacl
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
[]

[Outputs]
  exodus = false
[]
