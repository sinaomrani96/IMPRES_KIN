//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html

#pragma once

#include "AuxKernel.h"
#include "PorousFlowCapillaryPressure.h"

/**
 * Outputs capillary pressure evaluated by a PorousFlowCapillaryPressure UserObject.
 */
class ImpresKinCapillaryPressureAux : public AuxKernel
{
public:
  static InputParameters validParams();

  ImpresKinCapillaryPressureAux(const InputParameters & parameters);

protected:
  virtual Real computeValue() override;

  /// Capillary-pressure UserObject to evaluate
  const PorousFlowCapillaryPressure & _capillary_pressure;
  /// Phase saturations at quadrature points
  const MaterialProperty<std::vector<Real>> & _saturation;
  /// Liquid-phase index
  const unsigned int _liquid_phase;
};
