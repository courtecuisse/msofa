#ifndef SCENEPARSER_H
#define SCENEPARSER_H

#include <string>

class Node;

namespace SceneParser {

// Read the small XML subset used by microSOFA scene files without a GUI or
// toolkit dependency. On failure, root remains null and error describes the
// first malformed construct.
bool readFile(const std::string& filename, Node*& root, std::string& error);

}

#endif
