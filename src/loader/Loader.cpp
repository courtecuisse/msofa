#include <loader/Loader.h>
#include <GL/gl.h>
#include <iostream>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <core/Visitor.h>

Loader::Loader()
: BaseObject()
, d_filename("filename",std::string(),this)
, d_scale3d("scale3d",TVec3(1,1,1),this)
{

}

void Loader::init() {
    Topology * topo = this->getContext()->getTopology();

    if (topo == NULL) {
        std::cerr << "[scene error] Loader '" << this->getName()
                  << "' cannot find a Topology in its node.\n"
                  << "  Hint: add a topology component next to the loader or check the XML nesting."
                  << std::endl;
        return;
    }

    State * state = this->getContext()->getMstate();

    if (state == NULL) {
        std::cerr << "[scene error] Loader '" << this->getName()
                  << "' cannot find a mechanical State in its node.\n"
                  << "  Hint: add a MechanicalObject next to the loader or check the XML nesting."
                  << std::endl;
        return;
    }


    load(topo,state, getFullPath(d_filename.getValue().c_str()).c_str());
}

