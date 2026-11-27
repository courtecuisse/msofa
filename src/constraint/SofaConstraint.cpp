#include <constraint/SofaConstraint.h>
#include <state/State.h>
#include <algorithm>
#include <sstream>

BoxROI::BoxROI()
    : d_box("box", BoundingBox(), this)
    , d_drawBoxes("drawBoxes", false, this) {}

void BoxROI::init() {
    State* state = getContext()->getMstate();
    if (!state) return;
    BoundingBox box = d_box.getValue();
    for (int axis = 0; axis < 3; ++axis)
        if (box.min[axis] > box.max[axis])
            std::swap(box.min[axis], box.max[axis]);

    m_indices.clear();
    const std::vector<TVec3>& positions = state->get(VecID::restPosition);
    for (unsigned i = 0; i < positions.size(); ++i) {
        bool inside = true;
        for (int axis = 0; axis < 3; ++axis)
            inside = inside && positions[i][axis] >= box.min[axis]
                            && positions[i][axis] <= box.max[axis];
        if (inside) m_indices.push_back(static_cast<int>(i));
    }
}

FixedProjectiveConstraint::FixedProjectiveConstraint()
    : d_indices("indices", std::string(), this) {}

void FixedProjectiveConstraint::init() {
    m_indices.clear();
    const std::string value = d_indices.getValue();
    if (!value.empty() && value[0] == '@') {
        BoxROI* roi = dynamic_cast<BoxROI*>(getContext()->get(value));
        if (roi) m_indices = roi->getIndices();
        return;
    }

    std::stringstream stream(value);
    int index;
    while (stream >> index) m_indices.push_back(index);
}

void FixedProjectiveConstraint::applyConstraint(TVecId vectorId) {
    State* state = getContext()->getMstate();
    if (!state) return;
    std::vector<TVec3>& values = state->get(vectorId);
    for (unsigned i = 0; i < m_indices.size(); ++i)
        if (m_indices[i] >= 0 && static_cast<unsigned>(m_indices[i]) < values.size())
            values[m_indices[i]] = TVec3();
}

DECLARE_CLASS(BoxROI)
DECLARE_CLASS(FixedProjectiveConstraint)
