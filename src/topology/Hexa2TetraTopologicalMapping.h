#ifndef HEXA2TETRATOPOLOGICALMAPPING_H
#define HEXA2TETRATOPOLOGICALMAPPING_H

#include <core/BaseObject.h>

class Hexa2TetraTopologicalMapping : public BaseObject {
public:
    Data<std::string> d_input;
    Data<std::string> d_output;
    Data<bool> d_swapping;

    Hexa2TetraTopologicalMapping();
    void init();
};

class TetrahedronSetTopologyModifier : public BaseObject {};
class TriangleSetTopologyModifier : public BaseObject {};

#endif
