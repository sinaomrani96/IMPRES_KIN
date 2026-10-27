//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "PorousFlowFluidPropertiesBase.h"
#include "BrineFluidProperties.h"

/** AD density and viscosity material for brine. */
class ADImpresKinBrine : public ADPorousFlowFluidPropertiesBase
{
public:
  static InputParameters validParams();
  ADImpresKinBrine(const InputParameters & parameters);

protected:
  void initQpStatefulProperties() override;
  void computeQpProperties() override;

  const BrineFluidProperties * _brine_fp;
  const SinglePhaseFluidProperties * _water_fp;
  const bool _is_xnacl_nodal;
  const ADVariableValue & _xnacl;
};
