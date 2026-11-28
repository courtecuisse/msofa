#include <gui/glut_methods.h>
#include <GL/glew.h>
#if defined(_WIN32)
#  include <GL/wglew.h>
#elif defined(__linux__)
#  include <GL/glxew.h>
#endif
#include <GL/gl.h>
#include <GL/glu.h>
#include <iostream>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <core/Node.h>
#include <stdio.h>

#if defined(_WIN32)
#  include <windows.h>
#elif defined(__linux__)
#  include <unistd.h>
#endif

namespace {

bool disableVerticalSync(std::string & status)
{
#if defined(_WIN32)
    if (wglewInit() != GLEW_OK || !WGLEW_EXT_swap_control ||
        !wglSwapIntervalEXT || !wglGetSwapIntervalEXT) {
        status = "VSync: cannot query WGL swap control";
        return false;
    }

    if (!wglSwapIntervalEXT(0)) {
        status = "VSync: driver rejected swap interval 0";
        return false;
    }

    const int interval = wglGetSwapIntervalEXT();
    if (interval != 0) {
        status = "VSync: still enabled (driver override)";
        return false;
    }

    status = "VSync: disabled (swap interval 0)";
    return true;
#elif defined(__linux__)
    if (glxewInit() != GLEW_OK) {
        status = "VSync: cannot initialize GLX extensions";
        return false;
    }

    Display * display = glXGetCurrentDisplay();
    const GLXDrawable drawable = glXGetCurrentDrawable();
    if (!display || drawable == 0) {
        status = "VSync: no current GLX drawable";
        return false;
    }

    if (GLXEW_EXT_swap_control && glXSwapIntervalEXT &&
        GLXEW_VERSION_1_3 && glXQueryDrawable) {
        glXSwapIntervalEXT(display, drawable, 0);
        unsigned int interval = 1;
        glXQueryDrawable(display, drawable, GLX_SWAP_INTERVAL_EXT, &interval);
        if (interval == 0) {
            status = "VSync: disabled (swap interval 0)";
            return true;
        }
        status = "VSync: still enabled (driver override)";
        return false;
    }

    if (GLXEW_MESA_swap_control && glXSwapIntervalMESA &&
        glXGetSwapIntervalMESA && glXSwapIntervalMESA(0) == 0 &&
        glXGetSwapIntervalMESA() == 0) {
        status = "VSync: disabled (swap interval 0)";
        return true;
    }

    status = "VSync: swap interval 0 is unavailable";
    return false;
#else
    status = "VSync: unsupported platform";
    return false;
#endif
}

}


#define Q(x) #x
#define QUOTE(x) Q(x)

#ifndef PLUGIN_DATA_DIR
#define PLUGIN_DATA_DIR_ ""
#else
#define PLUGIN_DATA_DIR_ QUOTE(PLUGIN_DATA_DIR)
#endif

/// Get the full path of the current process. The given filename should be the value of argv[0].
std::string getProcessFullPath(const char* filename)
{
    if (!filename || filename[0] == '\0') return std::string();

#if defined(_WIN32)
    char path[MAX_PATH] = {};
    const DWORD length = GetModuleFileNameA(NULL, path, MAX_PATH);
    if (length > 0 && length < MAX_PATH) return std::string(path, length);
#elif defined(__linux__)
    if (filename[0] != '/') {
        char path[1024];
        memset(path,0,sizeof(path));
        if (readlink("/proc/self/exe",path,sizeof(path)-1) == -1)
          std::cerr <<"Error: can't read the contents of the link." << std::endl;
        if (path[0])
            return path;
        else
            std::cout << "ERROR: can't get current process path..." << std::endl;
    }
#endif

    return filename;
}

std::string getParentDir(std::string path)
{
    std::string::size_type pos = path.find_last_of("/\\");
    if (pos == std::string::npos)
        return ""; // no directory
    else {
        std::string res = path.substr(0,pos);
        if (!res.empty()) res += '/';
        return res;
    }
}

std::string Gui::getFullPath(const char * fn) {
    {
        std::string filename = fn;
        std::ifstream f(filename.c_str());
        if (f.good()) return filename;
    }

    {
        std::string m_parentSceneDir = getParentDir(m_simulation.getFileName());

        std::string filename = m_parentSceneDir + fn;
        std::ifstream f(filename.c_str());
        if (f.good()) return filename;
    }

    {
        std::string filename = m_parentProcessDir + fn;
        std::ifstream f(filename.c_str());
        if (f.good()) return filename;
    }

    {
        std::string filename = std::string(PLUGIN_DATA_DIR_) + fn;
        std::ifstream f(filename.c_str());
        if (f.good()) return filename;
    }

    {
        std::string filename = std::string(PLUGIN_DATA_DIR_) + "data/" + fn;
        std::ifstream f(filename.c_str());
        if (f.good()) return filename;
    }

    return std::string(fn);
}


Gui::Gui() {
    m_background_color = TColor(1.0f, 1.0f, 1.0f, 0.0f);
    m_window_width = 800;
    m_window_height = 600;

    m_mouse_x = 0;
    m_mouse_y = 0;
    m_camera_mode = -1;
    m_deviceName = "CPU";
    m_vsyncStatus = "VSync: not initialized";
    m_vsyncDisabled = false;

    m_displayFlag.flag = 1<<DisplayFlag::STATS | 1<<DisplayFlag::VISUAL;
    m_showSceneGraph = false;
}

bool Gui::initSimulation(int /*argc*/, char ** argv) {
    m_parentProcessDir = getProcessFullPath(argv[0]);
    m_parentProcessDir = getParentDir(m_parentProcessDir);


    return m_simulation.read_scene(argv[1]);
}

void Gui::initGL() {
    const GLenum glewStatus = glewInit();
    if (glewStatus != GLEW_OK) {
        std::cerr << "Cannot initialize OpenGL extensions: "
                  << glewGetErrorString(glewStatus) << std::endl;
    }

    m_vsyncDisabled = disableVerticalSync(m_vsyncStatus);
    std::ostream & vsyncLog = m_vsyncDisabled ? std::cout : std::cerr;
    vsyncLog << m_vsyncStatus << std::endl;

    glMatrixMode   ( GL_MODELVIEW );  // Select The Model View Matrix
    glLoadIdentity ( );    // Reset The Model View Matrix

    glClearColor ( m_background_color[0], m_background_color[1], m_background_color[2], m_background_color[3] );

    m_simulation.init();

//    reshape(m_window_width, m_window_height);
}

void Gui::reshape(int w, int h) {
    TReal simulation_size = m_simulation.getSize();

    m_window_width = w;
    m_window_height = h;

    glViewport(0, 0, w, h);
    glMatrixMode   ( GL_PROJECTION );  // Select The Projection Matrix
    glLoadIdentity ( );                // Reset The Projection Matrix
    gluPerspective ( 40, (GLdouble)w / (GLdouble)h, 0.001*simulation_size, 100.0*simulation_size );
    glMatrixMode   ( GL_MODELVIEW );  // Select The Model View Matrix
}

void Gui::display() {
    glClear ( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

    m_simulation.render(m_displayFlag);
}

void Gui::idle() {
    m_simulation.step();
}

void Gui::motion(int x, int y) {
    int dx = x - m_mouse_x;
    int dy = y - m_mouse_y;

    m_mouse_x = x;
    m_mouse_y = y;

    if (m_camera_mode == 0) m_simulation.rotateCamera(dx,dy);
    else if (m_camera_mode == 1) m_simulation.translateCamera(dx,dy);
    else if (m_camera_mode == 2) m_simulation.zoomCamera(dx,dy);
    else if (m_camera_mode == 3) m_simulation.updatePickingForce(x,y);
    else if (m_camera_mode == 4) m_simulation.updatePickingConstraint(x,y);
}

void Gui::mouse(MOUSE_BUTTON button, MOUSE_STATE state, bool shift, int x, int y) {
    m_camera_mode = -1;
    motion(x,y);

    switch(button)
    {
        case LEFT_BUTTON :
            if (state == STATE_DOWN) {
                if (shift) {
                    m_simulation.startForcePicking(x,y);
                    m_camera_mode = 3;
                } else {
                    m_camera_mode = 0;
                }
            } else m_simulation.stopForcePicking();

            break;
        case RIGHT_BUTTON :
            if (state == STATE_DOWN) {
                if (shift) {
                    m_simulation.startConstraintPicking(x,y);
                    m_camera_mode = 4;
                } else {
                    m_camera_mode = 1;
                }
            } else m_simulation.stopConstraintPicking();

            break;
        case WHEEL_UP:
            m_simulation.zoomCamera(0,10);
            break;
        case WHEEL_DOWN:
            m_simulation.zoomCamera(0,-10);
            break;
    }
}
