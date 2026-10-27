#include "ImpresKinApp.h"
#include "Moose.h"
#include "AppFactory.h"
#include "ModulesApp.h"
#include "MooseSyntax.h"

InputParameters
ImpresKinApp::validParams()
{
  InputParameters params = MooseApp::validParams();
  params.set<bool>("use_legacy_material_output") = false;
  params.set<bool>("use_legacy_initial_residual_evaluation_behavior") = false;
  return params;
}

ImpresKinApp::ImpresKinApp(const InputParameters & parameters) : MooseApp(parameters)
{
  ImpresKinApp::registerAll(_factory, _action_factory, _syntax);
}

ImpresKinApp::~ImpresKinApp() {}

void
ImpresKinApp::registerAll(Factory & f, ActionFactory & af, Syntax & syntax)
{
  ModulesApp::registerAllObjects<ImpresKinApp>(f, af, syntax);
  Registry::registerObjectsTo(f, {"ImpresKinApp"});
  Registry::registerActionsTo(af, {"ImpresKinApp"});

  /* register custom execute flags, action syntax, etc. here */
}

void
ImpresKinApp::registerApps()
{
  registerApp(ImpresKinApp);
}

/***************************************************************************************************
 *********************** Dynamic Library Entry Points - DO NOT MODIFY ******************************
 **************************************************************************************************/
extern "C" void
ImpresKinApp__registerAll(Factory & f, ActionFactory & af, Syntax & s)
{
  ImpresKinApp::registerAll(f, af, s);
}
extern "C" void
ImpresKinApp__registerApps()
{
  ImpresKinApp::registerApps();
}
