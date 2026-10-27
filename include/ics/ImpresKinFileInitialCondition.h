

#pragma once

#include "InitialCondition.h"
#include "ImpresKinGridField.h"

class InputParameters;
class ImpresKinFileInitialCondition;
namespace libMesh
{
class Point;
}

class ImpresKinFileInitialCondition : public InitialCondition
{
public:
  static InputParameters validParams();

  ImpresKinFileInitialCondition(const InputParameters & parameters);
  virtual Real value(const Point & p) override;

private:
  ImpresKinGridField _var_field;
};
