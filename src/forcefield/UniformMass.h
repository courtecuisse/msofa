#ifndef UNIFORMMASS_H
#define UNIFORMMASS_H

#include <forcefield/ForceField.h>

class UniformMass : public ForceField {
public:

    Data<double> d_mass;
    Data<double> d_totalMass;

    UniformMass();

    void init();

    // MSOFA_STUDENT_TASK: accumulate nodal gravity forces m*g.
    void addForce(TVecId f);

    // MSOFA_STUDENT_TASK: apply the diagonal mass matrix to dx.
    void addDForce(MechanicalParams params, TVecId result, TVecId input);

    // MSOFA_STUDENT_TASK: solve the diagonal system M*a=f.
    void accFromF(TVecId a, TVecId f);

};

class SolveMassVisitor : public Visitor {
public:
    SolveMassVisitor(TVecId a,TVecId f) {
        m_a = a;
        m_f = f;
    }

    bool processObject(BaseObject * o) {
        if (dynamic_cast<UniformMass *>(o)) {
            ((UniformMass *) o)->accFromF(m_a,m_f);
        }

        return true;
    }

    TVecId m_f;
    TVecId m_a;
};

#endif
