#include <stdio.h>
#include <integrator/EulerImplicit.h>
#include <constraint/Constraint.h>
#include <core/Visitor.h>
#include <core/Context.h>
#include <solver/Solver.h>
#include <mapping/Mapping.h>

EulerImplicit::EulerImplicit()
: d_rayleighMass("rayleighMass",0.1,this)
, d_rayleighStiffness("rayleighStiffness",0.1,this)
, d_vdamping("vdamping",1.0,this)
{}

// MSOFA_STUDENT_TASK: assemble b, configure matrix-free A, solve, then integrate.
////// TODO : implement this function
//void EulerImplicit::step(double dt) {}

DECLARE_CLASS(EulerImplicit)
DECLARE_ALIAS(EulerImplicitIntegrationScheme, EulerImplicit)
DECLARE_ALIAS(EulerImplicitSolver, EulerImplicit)
