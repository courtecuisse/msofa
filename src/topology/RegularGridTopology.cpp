#include <topology/RegularGridTopology.h>
#include <algorithm>

RegularGridTopology::RegularGridTopology()
    : d_n("n", TVec3(2, 2, 2), this)
    , d_min("min", TVec3(0, 0, 0), this)
    , d_max("max", TVec3(1, 1, 1), this) {}

void RegularGridTopology::init() {
    const TVec3 requested = d_n.getValue();
    const unsigned nx = std::max(2u, static_cast<unsigned>(requested[0]));
    const unsigned ny = std::max(2u, static_cast<unsigned>(requested[1]));
    const unsigned nz = std::max(2u, static_cast<unsigned>(requested[2]));
    const TVec3 pmin = d_min.getValue();
    const TVec3 step((d_max.getValue()[0] - pmin[0]) / (nx - 1),
                     (d_max.getValue()[1] - pmin[1]) / (ny - 1),
                     (d_max.getValue()[2] - pmin[2]) / (nz - 1));

    m_positions.clear();
    m_tetras.clear();
    m_positions.reserve(nx * ny * nz);
    m_tetras.reserve((nx - 1) * (ny - 1) * (nz - 1) * 6);

    for (unsigned k = 0; k < nz; ++k)
        for (unsigned j = 0; j < ny; ++j)
            for (unsigned i = 0; i < nx; ++i)
                m_positions.push_back(TVec3(pmin[0] + i * step[0],
                                            pmin[1] + j * step[1],
                                            pmin[2] + k * step[2]));

    const unsigned slice = nx * ny;
    for (unsigned k = 0; k + 1 < nz; ++k) {
        for (unsigned j = 0; j + 1 < ny; ++j) {
            for (unsigned i = 0; i + 1 < nx; ++i) {
                const unsigned v000 = i + nx * j + slice * k;
                const unsigned v100 = v000 + 1;
                const unsigned v010 = v000 + nx;
                const unsigned v110 = v010 + 1;
                const unsigned v001 = v000 + slice;
                const unsigned v101 = v001 + 1;
                const unsigned v011 = v001 + nx;
                const unsigned v111 = v011 + 1;
                m_tetras.push_back(TTetra(v000, v100, v110, v111));
                m_tetras.push_back(TTetra(v000, v110, v010, v111));
                m_tetras.push_back(TTetra(v000, v010, v011, v111));
                m_tetras.push_back(TTetra(v000, v011, v001, v111));
                m_tetras.push_back(TTetra(v000, v001, v101, v111));
                m_tetras.push_back(TTetra(v000, v101, v100, v111));
            }
        }
    }
}

DECLARE_CLASS(RegularGridTopology)
