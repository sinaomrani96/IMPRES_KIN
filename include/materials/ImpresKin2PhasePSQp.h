//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "PorousFlow2PhasePS.h"

/**
 * Two-phase pressure-saturation material that passes the active quadrature-point index to a
 * spatially varying capillary-pressure UserObject.
 */
template <bool is_ad>
class ImpresKin2PhasePSQpTempl : public PorousFlow2PhasePSTempl<is_ad>
{
public:
  static InputParameters validParams();

  ImpresKin2PhasePSQpTempl(const InputParameters & parameters);

protected:
  void buildQpPPSS();

  virtual void initQpStatefulProperties() override;
  virtual void computeQpProperties() override;

  using PorousFlow2PhasePSTempl<is_ad>::_phase0_porepressure;
  using PorousFlow2PhasePSTempl<is_ad>::_phase0_gradp_qp;
  using PorousFlow2PhasePSTempl<is_ad>::_phase0_porepressure_varnum;
  using PorousFlow2PhasePSTempl<is_ad>::_pvar;
  using PorousFlow2PhasePSTempl<is_ad>::_phase1_saturation;
  using PorousFlow2PhasePSTempl<is_ad>::_phase1_grads_qp;
  using PorousFlow2PhasePSTempl<is_ad>::_phase1_saturation_varnum;
  using PorousFlow2PhasePSTempl<is_ad>::_svar;
  using PorousFlow2PhasePSTempl<is_ad>::_pc_uo;

  usingPorousFlowVariableBaseMembers;
};

typedef ImpresKin2PhasePSQpTempl<false> ImpresKin2PhasePSQp;
typedef ImpresKin2PhasePSQpTempl<true> ADImpresKin2PhasePSQp;
