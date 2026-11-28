#ifndef TETRAHEDRONFEMFORCEFIELD_H
#define TETRAHEDRONFEMFORCEFIELD_H

#include <forcefield/ForceField.h>
#include <state/State.h>
#include <topology/Topology.h>

class LinearTetrahedronFEMForceField : public ForceField {
public:

    Data<double> d_youngModulus;
    Data<double> d_poissonRatio;
    LinearTetrahedronFEMForceField();

    // MSOFA_STUDENT_TASK: precompute D, B, positive volume and one Ke per tetrahedron.
    void init();

    // MSOFA_STUDENT_TASK: gather u, compute -Ke*u and scatter the linear forces.
    void addForce(TVecId f);

    // MSOFA_STUDENT_TASK: apply the linear tangent stiffness without global assembly.
    void addDForce(MechanicalParams params, TVecId result, TVecId input);

protected:
    std::vector<TMat12x12> m_vecKe;

};

// Implicit-section comparison: assemble and keep the complete global K.
// Explicit integration uses LinearTetrahedronFEMForceField::addForce instead.
class DenseTetrahedronFEMForceField : public LinearTetrahedronFEMForceField {
public:
    DenseTetrahedronFEMForceField();

    // MSOFA_STUDENT_TASK: compute Ke, allocate 3N x 3N K and scatter-add each Ke.
    void init();

    // MSOFA_STUDENT_TASK: compute the linear force with the assembled dense K.
    void addForce(TVecId f);

    // MSOFA_STUDENT_TASK: compute the tangent product with the assembled dense K.
    void addDForce(MechanicalParams params, TVecId result, TVecId input);

protected:
    DenseMatrix m_K;
};

// The component name used by SOFA scenes is also the actual C++ class.  The
// corotational formulation deliberately extends the linear one so that its
// initialization and force computations depend on the inherited local Ke.
class TetrahedronFEMForceField : public LinearTetrahedronFEMForceField {
public:
    TetrahedronFEMForceField();

    // Accept SOFA's legacy "method" attribute without exposing it as microSOFA Data.
    void setAttribute(const char * name, const char * value) override;

    // Provided inheritance bridge: run linear init, then create each rest frame.
    void init() override;

    // MSOFA_STUDENT_TASK: compute an orthonormal frame from three tetrahedron points.
    TMat3x3 computeFrame(const std::vector<TVec3> & positions,
                         const TTetra & tetrahedron) const;

    // MSOFA_STUDENT_TASK: remove rigid rotation, apply Ke, rotate and scatter forces.
    void addForce(TVecId f) override;

    // MSOFA_STUDENT_TASK: rotate the differential vectors around the linear Ke product.
    void addDForce(MechanicalParams params, TVecId result, TVecId input) override;

protected:
    std::vector<TMat3x3> m_inverseRestFrames;
    std::vector<TMat3x3> m_rotations;

};


#endif
