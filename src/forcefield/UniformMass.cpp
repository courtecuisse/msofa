#include <stdio.h>
#include <forcefield/UniformMass.h>
#include <state/State.h>

UniformMass::UniformMass()
: d_mass("mass",1.0,this)
, d_totalMass("totalMass",-1.0,this)
{}

void UniformMass::init() {
    State* state = getContext()->getMstate();
    if (d_totalMass.getValue() >= 0.0 && state && state->size() != 0)
        d_mass.setValue(d_totalMass.getValue() / state->size());
}

// MSOFA_STUDENT_TASK: accumulate gravity m*g in the force vector.
//// TODO : implement this function
//void UniformMass::addForce(TVecId v_f) {}

// MSOFA_STUDENT_TASK: apply the diagonal mass matrix with the requested factor.
//// TODO : implement this function
//void UniformMass::addDForce(MechanicalParams params,TVecId vdx,TVecId vdf) {}

// MSOFA_STUDENT_TASK: solve M*a=f using the lumped diagonal mass.
//// TODO : implement this function
//void UniformMass::accFromF(TVecId va, TVecId vf) {}

DECLARE_CLASS(UniformMass)
