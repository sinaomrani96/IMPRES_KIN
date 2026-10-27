#include "ImpresKinFileInitialCondition.h"

registerMooseObject("ImpresKinApp", ImpresKinFileInitialCondition);

InputParameters
ImpresKinFileInitialCondition::validParams()
{
  InputParameters params = InitialCondition::validParams();
  params.addRequiredParam<std::string>("file_name",
                                       "The name of the file that contains one variables values");
  return params;
}

ImpresKinFileInitialCondition::ImpresKinFileInitialCondition(const InputParameters & parameters)
  : InitialCondition(parameters), _var_field(getParam<std::string>("file_name"))
{
}

Real
ImpresKinFileInitialCondition::value(const Point & /*p*/)
{
  return _var_field.value(_current_elem->true_centroid());
}
