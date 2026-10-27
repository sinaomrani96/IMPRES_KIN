//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html
#include "ImpresKinTestApp.h"
#include "ImpresKinApp.h"
#include "Moose.h"
#include "AppFactory.h"
#include "MooseSyntax.h"

InputParameters
ImpresKinTestApp::validParams()
{
  InputParameters params = ImpresKinApp::validParams();
  params.set<bool>("use_legacy_material_output") = false;
  params.set<bool>("use_legacy_initial_residual_evaluation_behavior") = false;
  return params;
}

ImpresKinTestApp::ImpresKinTestApp(const InputParameters & parameters) : MooseApp(parameters)
{
  ImpresKinTestApp::registerAll(
      _factory, _action_factory, _syntax, getParam<bool>("allow_test_objects"));
}

ImpresKinTestApp::~ImpresKinTestApp() {}

void
ImpresKinTestApp::registerAll(Factory & f, ActionFactory & af, Syntax & s, bool use_test_objs)
{
  ImpresKinApp::registerAll(f, af, s);
  if (use_test_objs)
  {
    Registry::registerObjectsTo(f, {"ImpresKinTestApp"});
    Registry::registerActionsTo(af, {"ImpresKinTestApp"});
  }
}

void
ImpresKinTestApp::registerApps()
{
  registerApp(ImpresKinApp);
  registerApp(ImpresKinTestApp);
}

/***************************************************************************************************
 *********************** Dynamic Library Entry Points - DO NOT MODIFY ******************************
 **************************************************************************************************/
// External entry point for dynamic application loading
extern "C" void
ImpresKinTestApp__registerAll(Factory & f, ActionFactory & af, Syntax & s)
{
  ImpresKinTestApp::registerAll(f, af, s);
}
extern "C" void
ImpresKinTestApp__registerApps()
{
  ImpresKinTestApp::registerApps();
}
