#ifndef SOFACONSTRAINT_H
#define SOFACONSTRAINT_H

#include <constraint/Constraint.h>
#include <vector>

class BoxROI : public BaseObject {
public:
    Data<BoundingBox> d_box;
    Data<bool> d_drawBoxes;

    BoxROI();
    void init();
    const std::vector<int>& getIndices() const { return m_indices; }

private:
    std::vector<int> m_indices;
};

class FixedProjectiveConstraint : public Constraint {
public:
    Data<std::string> d_indices;

    FixedProjectiveConstraint();
    void init();
    void applyConstraint(TVecId vectorId);

private:
    std::vector<int> m_indices;
};

#endif
