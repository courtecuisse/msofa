#include <loader/VTUReader.h>
#include <state/State.h>
#include <topology/Topology.h>
#include <algorithm>
#include <fstream>
#include <sstream>

namespace {
std::string dataArray(const std::string& xml, const std::string& section,
                      const std::string& name = std::string()) {
    const std::size_t first = xml.find("<" + section);
    const std::size_t last = xml.find("</" + section + ">", first);
    if (first == std::string::npos || last == std::string::npos) return {};
    std::size_t array = first;
    while ((array = xml.find("<DataArray", array)) != std::string::npos && array < last) {
        const std::size_t tagEnd = xml.find('>', array);
        const std::string tag = xml.substr(array, tagEnd - array);
        if (tag.find("format=\"ascii\"") == std::string::npos) return {};
        if (name.empty() || tag.find("Name=\"" + name + "\"") != std::string::npos) {
            const std::size_t end = xml.find("</DataArray>", tagEnd);
            return xml.substr(tagEnd + 1, end - tagEnd - 1);
        }
        array = tagEnd + 1;
    }
    return {};
}
}

bool loadAsciiVTU(const char* filename, Topology* topology, State* state,
                  const TVec3& scale, bool flipTetra) {
    std::ifstream input(filename);
    if (!input) return false;
    std::stringstream buffer;
    buffer << input.rdbuf();
    const std::string xml = buffer.str();

    const std::string pointText = dataArray(xml, "Points");
    const std::string connectivityText = dataArray(xml, "Cells", "connectivity");
    const std::string offsetsText = dataArray(xml, "Cells", "offsets");
    const std::string typesText = dataArray(xml, "Cells", "types");
    if (pointText.empty() || connectivityText.empty() ||
        offsetsText.empty() || typesText.empty()) return false;

    std::istringstream points(pointText), connectivity(connectivityText),
                       offsets(offsetsText), types(typesText);
    TVec3 point;
    while (points >> point[0] >> point[1] >> point[2]) {
        for (int axis = 0; axis < 3; ++axis) point[axis] *= scale[axis];
        state->addPoint(point);
    }

    std::vector<int> indices;
    int index;
    while (connectivity >> index) indices.push_back(index);
    int begin = 0, end = 0, type = 0;
    while (offsets >> end && types >> type) {
        if (begin < 0 || end < begin || end > static_cast<int>(indices.size())) return false;
        if (type == 10 && end - begin == 4) {
            TTetra tetra(indices[begin], indices[begin + 1], indices[begin + 2], indices[begin + 3]);
            if (flipTetra) std::swap(tetra[2], tetra[3]);
            topology->getTetras().push_back(tetra);
        } else if (type == 5 && end - begin == 3) {
            topology->getTriangles().push_back(
                TTriangle(indices[begin], indices[begin + 1], indices[begin + 2]));
        }
        begin = end;
    }
    return true;
}
