#include <stdio.h>
#include <state/State.h>
#include <topology/Topology.h>
#include <core/Visitor.h>
#include <core/Context.h>
#include <mapping/Mapping.h>

State::State() {
    m_size = 0;
    m_mapped = false;
}

// MSOFA_STUDENT_TASK: clear a vector and handle the empty case.
//// TODO : implement this function
//void State::vClear(TVecId va) {}

// MSOFA_STUDENT_TASK: compute a=h*b with explicit size handling.
//// TODO : implement this function
//void State::vEqBF(TVecId va,TVecId vb,TReal  h) {}

// MSOFA_STUDENT_TASK: accumulate a+=h*b and check compatible sizes.
//// TODO : implement this function
//void State::vPEqBF(TVecId va,TVecId vb,TReal  h) {}

// MSOFA_STUDENT_TASK: compute result=a+h*b, including aliased inputs.
//// TODO : implement this function
//void State::vOp(TVecId vres, TVecId va, TVecId vb, TReal f ) {}

// MSOFA_STUDENT_TASK: sum point-wise Euclidean dot products.
//// TODO : implement this function
//TReal State::vDot(TVecId va, TVecId vb) {}

void State::addPoint(TVec3 p) {
    std::vector<TVec3> & X = this->get(VecID::position);
    std::vector<TVec3> & X0 = this->get(VecID::restPosition);

    X.push_back(p);
    X0.push_back(p);

    m_size = X0.size();
}

unsigned State::size() {
    return m_size;
}

void State::computeBBox(BoundingBox & min_bbox) {
    std::vector<TVec3> & X = this->get(VecID::position);

    for (unsigned i=0;i<X.size();i++) {
        if (X[i][0] < min_bbox.min[0]) min_bbox.min[0] = X[i][0];
        if (X[i][1] < min_bbox.min[1]) min_bbox.min[1] = X[i][1];
        if (X[i][2] < min_bbox.min[2]) min_bbox.min[2] = X[i][2];

        if (X[i][0] > min_bbox.max[0]) min_bbox.max[0] = X[i][0];
        if (X[i][1] > min_bbox.max[1]) min_bbox.max[1] = X[i][1];
        if (X[i][2] > min_bbox.max[2]) min_bbox.max[2] = X[i][2];
    }
}

std::vector<TVec3> & State::get(TVecId v) {
    std::map<TVecId,std::vector<TVec3> *>::iterator it = m_mapState.find(v);

    if (it == m_mapState.end()) {
        std::vector<TVec3> * res = new std::vector<TVec3>();
        res->resize(size());

        if (d_printLog.getValue()) {
            std::cout << this->getName() << " CREATE " << v << " with size " << size() << std::endl;
        }

        m_mapState[v] = res;
        return *res;
    } else {
        return *it->second;
    }
}

void State::setMapped(bool b) {
    m_mapped = b;
}

bool State::isMechanical() {
    return ! m_mapped;
}

DECLARE_CLASS(State)
