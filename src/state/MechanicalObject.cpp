#include <state/MechanicalObject.h>
#include <topology/SofaTopology.h>

MechanicalObject::MechanicalObject()
    : d_src("src", std::string(), this)
    , d_template("template", std::string(), this) {}

void MechanicalObject::init() {
    // A Loader may already have filled this state before its own init call.
    if (size() != 0 || d_src.getValue().empty()) return;

    TetrahedronSetTopologyContainer* topology =
        dynamic_cast<TetrahedronSetTopologyContainer*>(
            getContext()->get(d_src.getValue()));
    if (!topology) return;

    const std::vector<TVec3>& positions = topology->getPositions();
    for (std::vector<TVec3>::const_iterator it = positions.begin();
         it != positions.end(); ++it)
        addPoint(*it);
}

DECLARE_CLASS(MechanicalObject)
