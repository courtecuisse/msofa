#include <topology/Tetra2TriangleTopologicalMapping.h>
#include <topology/Topology.h>
#include <algorithm>
#include <map>

Tetra2TriangleTopologicalMapping::Tetra2TriangleTopologicalMapping()
    : d_input("input", std::string(), this)
    , d_output("output", std::string(), this) {}

void Tetra2TriangleTopologicalMapping::init() {
    Topology* input = dynamic_cast<Topology*>(getContext()->get(d_input.getValue()));
    Topology* output = dynamic_cast<Topology*>(getContext()->get(d_output.getValue()));
    if (!input || !output) return;

    struct Face { TTriangle oriented; unsigned count; };
    std::map<TTriangle, Face> faces;
    const std::vector<TTetra>& tetras = input->getTetras();
    for (unsigned i = 0; i < tetras.size(); ++i) {
        const TTetra& t = tetras[i];
        const TTriangle local[4] = {
            TTriangle(t[0], t[2], t[1]), TTriangle(t[0], t[1], t[3]),
            TTriangle(t[1], t[2], t[3]), TTriangle(t[2], t[0], t[3])};
        for (int f = 0; f < 4; ++f) {
            TTriangle key = local[f];
            std::sort(key.begin(), key.end());
            std::map<TTriangle, Face>::iterator it = faces.find(key);
            if (it == faces.end()) faces.insert(std::make_pair(key, Face{local[f], 1}));
            else ++it->second.count;
        }
    }

    std::vector<TTriangle>& triangles = output->getTriangles();
    triangles.clear();
    for (std::map<TTriangle, Face>::const_iterator it = faces.begin(); it != faces.end(); ++it)
        if (it->second.count == 1) triangles.push_back(it->second.oriented);
}

DECLARE_CLASS(Tetra2TriangleTopologicalMapping)
