#include <topology/Hexa2TetraTopologicalMapping.h>
#include <topology/RegularGridTopology.h>
#include <topology/Topology.h>
#include <iostream>

Hexa2TetraTopologicalMapping::Hexa2TetraTopologicalMapping()
    : d_input("input", std::string(), this)
    , d_output("output", std::string(), this)
    , d_swapping("swapping", false, this) {}

void Hexa2TetraTopologicalMapping::init() {
    RegularGridTopology* input = dynamic_cast<RegularGridTopology*>(
        getContext()->get(d_input.getValue()));
    Topology* output = dynamic_cast<Topology*>(
        getContext()->get(d_output.getValue()));
    if (!input || !output) {
        std::cerr << "Hexa2TetraTopologicalMapping: invalid input or output link\n";
        return;
    }
    output->getTetras() = input->getTetras();
}

DECLARE_CLASS(Hexa2TetraTopologicalMapping)
DECLARE_CLASS(TetrahedronSetTopologyModifier)
DECLARE_CLASS(TriangleSetTopologyModifier)
