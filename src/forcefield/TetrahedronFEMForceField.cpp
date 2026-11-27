#include <forcefield/TetrahedronFEMForceField.h>
#include <state/State.h>
#include <stdio.h>
#include <iostream>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <core/Visitor.h>

LinearTetrahedronFEMForceField::LinearTetrahedronFEMForceField()
: d_youngModulus("youngModulus",100.0,this)
, d_poissonRatio("poissonRatio",0.4,this)
{}

DenseTetrahedronFEMForceField::DenseTetrahedronFEMForceField() {}

CorotationalTetrahedronFEMForceField::CorotationalTetrahedronFEMForceField() {}

LegacyTetrahedronFEMForceField::LegacyTetrahedronFEMForceField()
: d_method("method","large",this) {}

// MSOFA_STUDENT_TASK: precompute D, B, positive volume and one Ke per tetrahedron.
//// TODO : implement this function
//void LinearTetrahedronFEMForceField::init() {}

// MSOFA_STUDENT_TASK: gather u, compute -Ke*u and scatter the linear forces.
//// TODO : implement this function
//void LinearTetrahedronFEMForceField::addForce(TVecId vf) {}

// MSOFA_STUDENT_TASK: apply the linear tangent stiffness without a global matrix.
//// TODO : implement this function
//void LinearTetrahedronFEMForceField::addDForce(MechanicalParams params,TVecId vdx,TVecId vdf) {}

// MSOFA_STUDENT_TASK: assemble one dense 3N x 3N matrix from the local Ke.
//// TODO : implement this function
//void DenseTetrahedronFEMForceField::init() {}

// MSOFA_STUDENT_TASK: evaluate -K(x-x0) with the assembled matrix.
//// TODO : implement this function
//void DenseTetrahedronFEMForceField::addForce(TVecId vf) {}

// MSOFA_STUDENT_TASK: evaluate the scaled dense tangent product.
//// TODO : implement this function
//void DenseTetrahedronFEMForceField::addDForce(
//    MechanicalParams params, TVecId vdx, TVecId vdf) {}

// MSOFA_STUDENT_TASK: initialize the linear model, then each rest frame.
//// TODO : implement this function
//void CorotationalTetrahedronFEMForceField::init() {}

// MSOFA_STUDENT_TASK: create an orthonormal frame from two tetrahedron edges.
//// TODO : implement this function
//TMat3x3 CorotationalTetrahedronFEMForceField::computeFrame(
//    const std::vector<TVec3> & positions, const TTetra & tetrahedron) const {}

// MSOFA_STUDENT_TASK: remove rigid rotation, apply Ke, rotate and scatter.
//// TODO : implement this function
//void CorotationalTetrahedronFEMForceField::addForce(TVecId vf) {}

// MSOFA_STUDENT_TASK: apply the rotated differential stiffness product.
//// TODO : implement this function
//void CorotationalTetrahedronFEMForceField::addDForce(
//    MechanicalParams params, TVecId vdx, TVecId vdf) {}

DECLARE_CLASS(LinearTetrahedronFEMForceField)
DECLARE_CLASS(DenseTetrahedronFEMForceField)
DECLARE_CLASS(CorotationalTetrahedronFEMForceField)
DECLARE_CLASS(LegacyTetrahedronFEMForceField)
DECLARE_ALIAS(TetrahedronFEMForceField, LegacyTetrahedronFEMForceField)
