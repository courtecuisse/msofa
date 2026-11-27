#ifndef MECHANICALOBJECT_H
#define MECHANICALOBJECT_H

#include <state/State.h>

class MechanicalObject : public State {
public:
    Data<std::string> d_src;
    Data<std::string> d_template;

    MechanicalObject();
    void init();
};

#endif
