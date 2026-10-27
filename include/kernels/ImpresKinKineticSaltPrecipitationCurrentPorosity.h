//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details

#pragma once

#include "ImpresKinKineticSaltPrecipitation.h"

/**
 * Kinetic salt precipitation and dissolution using the current porosity material property.
 *
 * Pair this kernel with a porosity model whose current value uses lagged solid mineral if a
 * loop-free, fully assembled Jacobian is required.  If current porosity depends on current
 * solid_salt, an additional off-diagonal porosity derivative with respect to solid_salt is needed.
 */
class ImpresKinKineticSaltPrecipitationCurrentPorosity : public ImpresKinKineticSaltPrecipitation
{
public:
  static InputParameters validParams();

  ImpresKinKineticSaltPrecipitationCurrentPorosity(const InputParameters & parameters);

protected:
  virtual Real computeQpResidual() override;
  virtual Real computeQpJacobian() override;
  virtual Real computeQpOffDiagJacobian(unsigned int jvar) override;

  Real computeQpCurrentPorosityJac(unsigned int pvar) const;
  Real netTransferCurrentPorosity() const;

  /// Current nodal porosity
  const MaterialProperty<Real> & _current_porosity;

  /// Derivative of current nodal porosity with respect to PorousFlow variables
  const MaterialProperty<std::vector<Real>> & _dcurrent_porosity_dvar;
};
