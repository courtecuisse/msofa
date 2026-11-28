#include <gui/glut_methods.h>
#include <core/TeachingContract.h>
#include <chrono>
#include <cstdlib>

Gui * gui;

std::string getFullPath(const char * fn) {
    return gui->getFullPath(fn);
}

int main(int argc, char **argv)
{
    if (argc == 2 && std::string(argv[1]) == "--learning-contract") {
        std::cout << msofa::teaching::learningContract << std::endl;
        return 0;
    }

    if (argc >= 4 && std::string(argv[1]) == "--benchmark-scene") {
        const int steps = std::atoi(argv[3]);
        if (steps <= 0) {
            std::cerr << "[argument error] The benchmark step count must be a positive integer.\n"
                      << "Usage: microSofa --benchmark-scene <scene.scn> <steps>"
                      << std::endl;
            return 2;
        }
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

    if (argc<2) {
        std::cerr << "[argument error] No scene file was provided.\n"
                  << "Usage: microSofa <scene.scn>\n"
                  << "Example: microSofa data/default.scn" << std::endl;
        return 1;
    }

    gui = new GuiGlut();
    if (!gui->init(argc,argv)) return 2;
    gui->run();

    return 0;
}
