#ifndef BOXCONSTRAINT_H
#define BOXCONSTRAINT_H

#include <core/BaseObject.h>
#include <constraint/Constraint.h>

class BoxConstraint : public Constraint {
public:

    Data<BoundingBox> d_box;

    BoxConstraint();

    // MSOFA_STUDENT_TASK: cache rest-position indices contained in d_box.
    void init();

    void draw(DisplayFlag flag);

    // MSOFA_STUDENT_TASK: project constrained vector entries to zero.
    void applyConstraint(TVecId f);

protected:
    std::vector<int> m_indices;

};
#endif
