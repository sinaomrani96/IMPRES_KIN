//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#include "ImpresKin2PhasePSQp.h"
#include "PorousFlowCapillaryPressure.h"

registerMooseObject("ImpresKinApp", ImpresKin2PhasePSQp);
registerMooseObject("ImpresKinApp", ADImpresKin2PhasePSQp);

template <bool is_ad>
InputParameters
ImpresKin2PhasePSQpTempl<is_ad>::validParams()
{
  InputParameters params = PorousFlow2PhasePSTempl<is_ad>::validParams();
  params.addClassDescription(
      "Calculates two-phase pressures and saturations while passing the current quadrature-point "
      "index to a spatially varying capillary-pressure UserObject");
  return params;
}

template <bool is_ad>
ImpresKin2PhasePSQpTempl<is_ad>::ImpresKin2PhasePSQpTempl(const InputParameters & parameters)
  : PorousFlow2PhasePSTempl<is_ad>(parameters)
{
}

template <bool is_ad>
void
ImpresKin2PhasePSQpTempl<is_ad>::initQpStatefulProperties()
{
  PorousFlowVariableBaseTempl<is_ad>::initQpStatefulProperties();
  buildQpPPSS();
}

template <bool is_ad>
void
ImpresKin2PhasePSQpTempl<is_ad>::computeQpProperties()
{
  PorousFlowVariableBaseTempl<is_ad>::computeQpProperties();

  buildQpPPSS();
  const auto dpc = _pc_uo.dCapillaryPressure(1.0 - _phase1_saturation[_qp], _qp);

  if (!_nodal_material)
  {
    (*_grads_qp)[_qp][0] = -_phase1_grads_qp[_qp];
    (*_grads_qp)[_qp][1] = _phase1_grads_qp[_qp];
    (*_gradp_qp)[_qp][0] = _phase0_gradp_qp[_qp];
    (*_gradp_qp)[_qp][1] = _phase0_gradp_qp[_qp] - dpc * (*_grads_qp)[_qp][1];
  }

  if constexpr (!is_ad)
  {
    if (_dictator.isPorousFlowVariable(_phase0_porepressure_varnum))
      for (const auto phase : make_range(_num_phases))
      {
        (*_dporepressure_dvar)[_qp][phase][_pvar] = 1.0;
        if (!_nodal_material)
          (*_dgradp_qp_dgradv)[_qp][phase][_pvar] = 1.0;
      }

    if (_dictator.isPorousFlowVariable(_phase1_saturation_varnum))
    {
      (*_dsaturation_dvar)[_qp][0][_svar] = -1.0;
      (*_dsaturation_dvar)[_qp][1][_svar] = 1.0;
      (*_dporepressure_dvar)[_qp][1][_svar] = -dpc;

      if (!_nodal_material)
      {
        (*_dgrads_qp_dgradv)[_qp][0][_svar] = -1.0;
        (*_dgrads_qp_dgradv)[_qp][1][_svar] = 1.0;

        const auto d2pc = _pc_uo.d2CapillaryPressure(1.0 - _phase1_saturation[_qp], _qp);
        (*_dgradp_qp_dv)[_qp][1][_svar] = d2pc * (*_grads_qp)[_qp][1];
        (*_dgradp_qp_dgradv)[_qp][1][_svar] = -dpc;
      }
    }
  }
}

template <bool is_ad>
void
ImpresKin2PhasePSQpTempl<is_ad>::buildQpPPSS()
{
  _saturation[_qp][0] = 1.0 - _phase1_saturation[_qp];
  _saturation[_qp][1] = _phase1_saturation[_qp];

  const auto pc = _pc_uo.capillaryPressure(1.0 - _phase1_saturation[_qp], _qp);
  _porepressure[_qp][0] = _phase0_porepressure[_qp];
  _porepressure[_qp][1] = _phase0_porepressure[_qp] + pc;
}

template class ImpresKin2PhasePSQpTempl<false>;
template class ImpresKin2PhasePSQpTempl<true>;
