#include <topology/SofaTopology.h>
#include <topology/RegularGridTopology.h>

TetrahedronSetTopologyContainer::TetrahedronSetTopologyContainer()
    : d_position("position", std::string(), this)
    , d_tetrahedra("tetrahedra", std::string(), this) {}

void TetrahedronSetTopologyContainer::init() {
    if (!d_position.getValue().empty()) {
        BaseObject* source = getContext()->get(d_position.getValue());
        if (RegularGridTopology* grid = dynamic_cast<RegularGridTopology*>(source))
            m_positions = grid->getPositions();
        else if (TetrahedronSetTopologyContainer* topology =
                     dynamic_cast<TetrahedronSetTopologyContainer*>(source))
            m_positions = topology->getPositions();
    }

    if (!d_tetrahedra.getValue().empty()) {
        BaseObject* source = getContext()->get(d_tetrahedra.getValue());
        if (RegularGridTopology* grid = dynamic_cast<RegularGridTopology*>(source))
            getTetras() = grid->getTetras();
        else if (Topology* topology = dynamic_cast<Topology*>(source))
            getTetras() = topology->getTetras();
    }
}

DECLARE_CLASS(TetrahedronSetTopologyContainer)
DECLARE_CLASS(TriangleSetTopologyContainer)
