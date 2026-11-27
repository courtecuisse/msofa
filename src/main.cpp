#include <gui/glut_methods.h>
#include <chrono>
#include <cstdlib>

Gui * gui;

std::string getFullPath(const char * fn) {
    return gui->getFullPath(fn);
}

int main(int argc, char **argv)
{
    if (argc >= 4 && std::string(argv[1]) == "--benchmark-scene") {
        const int steps = std::atoi(argv[3]);
        if (steps <= 0) return 2;
        gui = new GuiGlut();
        if (!gui->m_simulation.read_scene(argv[2])) return 2;
        gui->m_simulation.getRootNode()->init();
        const std::chrono::steady_clock::time_point begin =
            std::chrono::steady_clock::now();
        for (int i = 0; i < steps; ++i) gui->m_simulation.step();
        const double seconds = std::chrono::duration<double>(
            std::chrono::steady_clock::now() - begin).count();
        std::cout << steps << " steps in " << seconds << " s: "
                  << steps / seconds << " Hz" << std::endl;
        return 0;
    }

    if (argc >= 3 && std::string(argv[1]) == "--check-scene") {
        gui = new GuiGlut();
        if (!gui->m_simulation.read_scene(argv[2])) {
            std::cerr << "Error cannot read scene " << argv[2] << std::endl;
            return 2;
        }
        gui->m_simulation.getRootNode()->init();
        std::cout << "Scene loaded: " << argv[2] << std::endl;
        return 0;
    }

    if (argc<2) {
        std::cerr << "Error you need to specify a config file" << std::endl;
        return 1;
    }

    gui = new GuiGlut();
    gui->init(argc,argv);
    gui->run();

    return 0;
}

