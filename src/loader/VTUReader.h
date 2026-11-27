#ifndef VTUREADER_H
#define VTUREADER_H

#include <dataStructures.h>

class State;
class Topology;

bool loadAsciiVTU(const char* filename, Topology* topology, State* state,
                  const TVec3& scale, bool flipTetra);

#endif
