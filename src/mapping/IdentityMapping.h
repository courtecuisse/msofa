#ifndef IDENTITYMAPPING_H
#define IDENTITYMAPPING_H

#include <mapping/Mapping.h>

class IdentityMapping : public Mapping {
public:
    void init();
    void apply();
    void applyJT(TVecId) {}
};

#endif
