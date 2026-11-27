#ifndef DEFAULTANIMATIONLOOP_H
#define DEFAULTANIMATIONLOOP_H

#include <animationloop/AnimationLoop.h>

class DefaultAnimationLoop : public AnimationLoop {
public:

    // MSOFA_STUDENT_TASK: run integrators, then propagate mappings once.
    void step(double time);

};
#endif
