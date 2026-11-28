#ifndef GLUT_METHODS_H
#define GLUT_METHODS_H

#include <gui/Gui.h>

class GuiGlut : public Gui {
public :
    bool init(int argc, char ** argv);

    void run();

};

#endif
