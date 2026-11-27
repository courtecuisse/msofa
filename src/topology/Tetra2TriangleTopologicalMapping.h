#ifndef TETRA2TRIANGTOPOLOGICALMAPPING_H
#define TETRA2TRIANGTOPOLOGICALMAPPING_H

#include <core/BaseObject.h>

class Tetra2TriangleTopologicalMapping : public BaseObject {
public:
    Data<std::string> d_input;
    Data<std::string> d_output;

    Tetra2TriangleTopologicalMapping();
    void init();
};

#endif
