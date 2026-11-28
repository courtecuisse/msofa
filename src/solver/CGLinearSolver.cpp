#include <solver/CGLinearSolver.h>
#include <stdio.h>
#include <constraint/Constraint.h>
#include <core/Visitor.h>
#include <core/Context.h>
#include <forcefield/ForceField.h>

CGLinearSolver::CGLinearSolver()
: d_iteration("iterations",100,this)
, d_tolerance("tolerance",0.00001,this)
, d_threshold("threshold",0.00001,this)
, d_warmStart("warmStart",false,this)
, m_cg_iter(0) {}

namespace {
class SparseLDLSolverCompatibility : public CGLinearSolver {
public:
    SparseLDLSolverCompatibility()
        : d_template("template", std::string(), this) {}

private:
    Data<std::string> d_template;
};
}

void CGLinearSolver::buildMatrix(MechanicalParams param) {
    m_params = param;
}

// MSOFA_STUDENT_TASK: compute the projected matrix-free product A*x.
//// TODO : implement this function
//void CGLinearSolver::mulMatrixVector(TVecId x, TVecId b) {}

// MSOFA_STUDENT_TASK: implement CG and report convergence with a relative residual.
//// TODO : implement this function
//void CGLinearSolver::solve(TVecId x, TVecId b) {}

DECLARE_CLASS(CGLinearSolver)
// Scene compatibility only: microSOFA teaches one matrix-free solver. A SOFA
// SparseLDLSolver declaration therefore loads through the available CG solver.
DECLARE_ALIAS(SparseLDLSolver, SparseLDLSolverCompatibility)
