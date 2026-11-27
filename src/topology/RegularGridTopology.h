#ifndef REGULARGRIDTOPOLOGY_H
#define REGULARGRIDTOPOLOGY_H

#include <core/BaseObject.h>
#include <dataStructures.h>
#include <vector>

class RegularGridTopology : public BaseObject {
public:
    Data<TVec3> d_n;
    Data<TVec3> d_min;
    Data<TVec3> d_max;

    RegularGridTopology();
    void init();

    const std::vector<TVec3>& getPositions() const { return m_positions; }
    const std::vector<TTetra>& getTetras() const { return m_tetras; }

private:
    std::vector<TVec3> m_positions;
    std::vector<TTetra> m_tetras;
};

#endif
