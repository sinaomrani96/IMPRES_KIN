//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "MooseObjectUnitTest.h"
#include "ImpresKinWaterIFC67FluidProperties.h"

class ImpresKinWaterIFC67FluidPropertiesTest : public MooseObjectUnitTest
{
public:
  ImpresKinWaterIFC67FluidPropertiesTest() : MooseObjectUnitTest("ImpresKinApp")
  {
    InputParameters parameters = _factory.getValidParams("ImpresKinWaterIFC67FluidProperties");
    _fe_problem->addUserObject("ImpresKinWaterIFC67FluidProperties", "fp", parameters);
    _fp = &_fe_problem->getUserObject<ImpresKinWaterIFC67FluidProperties>("fp");
    _base_fp = &_fe_problem->getUserObject<SinglePhaseFluidProperties>("fp");
  }

protected:
  const ImpresKinWaterIFC67FluidProperties * _fp;
  const SinglePhaseFluidProperties * _base_fp;
};
