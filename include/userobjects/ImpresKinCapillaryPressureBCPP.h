//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "PorousFlowCapillaryPressureBC.h"

/**
 * Brooks-Corey capillary pressure with an inverse compatible with PorousFlow2PhasePP.
 *
 * PorousFlow2PhasePP supplies pc = p_liquid - p_gas, which is nonpositive. The forward
 * Brooks-Corey relation uses the positive pressure difference p_gas - p_liquid. This object keeps
 * the standard forward relation and reverses the sign only in the inverse saturation functions.
 */
class ImpresKinCapillaryPressureBCPP : public PorousFlowCapillaryPressureBC
{
public:
  static InputParameters validParams();

  ImpresKinCapillaryPressureBCPP(const InputParameters & parameters);

  virtual Real effectiveSaturation(Real pc, unsigned qp = 0) const override;
  virtual Real dEffectiveSaturation(Real pc, unsigned qp = 0) const override;
  virtual Real d2EffectiveSaturation(Real pc, unsigned qp = 0) const override;
};
