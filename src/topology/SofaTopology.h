#ifndef SOFATOPOLOGY_H
#define SOFATOPOLOGY_H

#include <topology/Topology.h>

class TetrahedronSetTopologyContainer : public Topology {
public:
    Data<std::string> d_position;
    Data<std::string> d_tetrahedra;

    TetrahedronSetTopologyContainer();
    void init();
    const std::vector<TVec3>& getPositions() const { return m_positions; }

private:
    std::vector<TVec3> m_positions;
};

class TriangleSetTopologyContainer : public Topology {};

#endif
