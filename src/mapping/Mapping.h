#ifndef MAPPING_H
#define MAPPING_H

#include <state/State.h>
#include <core/BaseObject.h>
#include <dataStructures.h>
#include <vector>
#include <core/Visitor.h>

class Mapping : public BaseObject {
public:

    Data<std::string> d_input;
    Data<std::string> d_output;

    Mapping()
    : d_input("input","..",this)
    , d_output("output",".",this) {
        m_stateFrom = NULL;
        m_stateTo = NULL;
    }


    void init() {
        BaseObject * obj1 = this->getContext()->get(d_input.getValue());
        BaseObject * obj2 = this->getContext()->get(d_output.getValue());

        if (obj1 == NULL || obj2 == NULL) {
            std::cerr << "Error Mapping " << this->getName()
                      << " cannot find its input or output" << std::endl;
            return;
        }

        Context * c1 = obj1->getContext();
        Context * c2 = obj2->getContext();

        if (c1 == NULL || c2 == NULL) {
            std::cerr << "Error Mapping " << this->getName()
                      << " cannot find its input or output context" << std::endl;
            return;
        }

        m_stateFrom = c1->getMstate();
        m_stateTo = c2->getMstate();

        if (m_stateFrom == NULL || m_stateTo == NULL) {
            std::cerr << "Error Mapping " << this->getName()
                      << " cannot find its input or output state" << std::endl;
            return;
        }

        m_stateTo->setMapped(true);
    }

    virtual void apply() = 0;

    virtual void applyJT(TVecId f) = 0;

protected:
    State * m_stateFrom;
    State * m_stateTo;

};

class MappingApplyJTVisitor : public Visitor {
public:

    MappingApplyJTVisitor(TVecId v) : Visitor(true) {
        m_v = v;
    }

    bool processObject(BaseObject * o) {
        if (dynamic_cast<Mapping *>(o)) {
            ((Mapping *) o)->applyJT(m_v);
        }

        return true;
    }

    TVecId m_v;
};


#endif
