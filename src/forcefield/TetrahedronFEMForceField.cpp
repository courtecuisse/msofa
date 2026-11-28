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

TetrahedronFEMForceField::TetrahedronFEMForceField() {}

void TetrahedronFEMForceField::setAttribute(
        const char * name, const char * value) {
    if (std::string(name) == "method") return;
    LinearTetrahedronFEMForceField::setAttribute(name,value);
}

void TetrahedronFEMForceField::init() {
    // Keep this qualified call in the student executable.  It guarantees on
    // every platform that a student Linear::init definition (even an empty
    // one) is the implementation used by the derived component.
    LinearTetrahedronFEMForceField::init();
    m_inverseRestFrames.clear();
    m_rotations.clear();

    Topology * topology = this->getContext()->getTopology();
    State * state = this->getContext()->getMstate();
    if (topology == NULL || state == NULL) {
        std::cerr << "Error TetrahedronFEMForceField " << this->getName()
                  << ": cannot initialize without a topology and a mechanical state"
                  << std::endl;
        return;
    }

    const std::vector<TTetra> & tetras = topology->getTetras();
    if (m_vecKe.size() != tetras.size()) {
        std::cerr << "Error TetrahedronFEMForceField " << this->getName()
                  << ": linear initialization produced " << m_vecKe.size()
                  << " local matrices for " << tetras.size()
                  << " tetrahedra; implement LinearTetrahedronFEMForceField::init first"
                  << std::endl;
        return;
    }

    const std::vector<TVec3> & rest = state->get(VecID::restPosition);
    m_inverseRestFrames.reserve(tetras.size());
    m_rotations.reserve(tetras.size());
    for (unsigned eindex = 0; eindex < tetras.size(); ++eindex) {
        const TMat3x3 restFrame = computeFrame(rest,tetras[eindex]);
        m_inverseRestFrames.push_back(restFrame.transpose());
        TMat3x3 identity;
        identity.identity();
        m_rotations.push_back(identity);
    }
}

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

// MSOFA_STUDENT_TASK: create an orthonormal frame from two tetrahedron edges.
//// TODO : implement this function
//TMat3x3 TetrahedronFEMForceField::computeFrame(
//    const std::vector<TVec3> & positions, const TTetra & tetrahedron) const {}

// MSOFA_STUDENT_TASK: remove rigid rotation, apply Ke, rotate and scatter.
//// TODO : implement this function
//void TetrahedronFEMForceField::addForce(TVecId vf) {}

// MSOFA_STUDENT_TASK: apply the rotated differential stiffness product.
//// TODO : implement this function
//void TetrahedronFEMForceField::addDForce(
//    MechanicalParams params, TVecId vdx, TVecId vdf) {}

DECLARE_CLASS(LinearTetrahedronFEMForceField)
DECLARE_CLASS(DenseTetrahedronFEMForceField)
DECLARE_CLASS(TetrahedronFEMForceField)
