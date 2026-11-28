#include <loader/MeshGmshLoader.h>
#include <iostream>
#include <fstream>

MeshGmshLoader::MeshGmshLoader() {}

bool MeshGmshLoader::read_msh_node(State * state,std::ifstream & in) {
    unsigned int nbp = 0;
    in >> nbp; // read the number of points

    // for all points
    int idx;
    for (unsigned int i=0;i<nbp;++i)
    {
        TVec3 pos;
        // read idx of the point (not used) and coordiantes X Y Z
        in >> idx >> pos[0] >> pos[1] >> pos[2];
        pos[0] *= d_scale3d.getValue()[0];
        pos[1] *= d_scale3d.getValue()[1];
        pos[2] *= d_scale3d.getValue()[2];

        state->addPoint(pos); // add the point in the mechanical object
    }

    std::string end;
    in >> end; // read the last line

    return (end == "$ENDNOD"); // check that the next line is $ENDNOD
}

bool MeshGmshLoader::read_msh_element(Topology * topo,std::ifstream & in) {
    unsigned int nbe = 0;
    in >> nbe; // read the number of tetras

    std::vector<TTetra> & tetras = topo->getTetras();

    for (unsigned int i=0;i<nbe;++i)
    {
        int idx,t1,t2,t3,t4;
        int a,b,c,d;
        // read the index of the tetra (not used, but indices in msh files start at 1)
        // read 4 int describing the type of the tetra 4 1 1 4 is a linear tetra
        // read 4 indices of points of the tetra
        in >> idx >> t1 >> t2 >> t3 >> t4 >> a >> b >> c >> d;

        if (t1==4 && t2==1 && t3==1 && t4==4) {
            tetras.push_back(TTetra(a-1,b-1,c-1,d-1));
        } else {
            std::cerr << "Cannot read element type " << t1 << " " << t2 << " "<< t3 << " " << t4 << std::endl;
            continue;
        }

    }

    std::string end;
    in >> end;
    return (end=="$ENDELM"); // check the last line
}


void MeshGmshLoader::load(Topology * topo,State * state, const char * filename) {

    std::ifstream in(filename);

    if (!in)
    {
        std::cerr << "[loader error] Cannot open the Gmsh mesh.\n"
                  << "  Loader: " << this->getName() << "\n"
                  << "  File: " << filename << "\n"
                  << "  Hint: check the filename and the scene working directory."
                  << std::endl;
        return;
    }

    std::string type;
    while (in >> type) {
        if (type == "$NOD") {
            if (! read_msh_node(state,in)) return ;
        } else if (type == "$ELM") {
            if (! read_msh_element(topo,in)) return ;
        }
    }

    if (d_printLog.getValue()) {
        std::cout << "Loader " << this->getName() << " loaded " << state->size() << " points and " << topo->getTetras().size() << " tetras" << std::endl;
    }

    in.close();
}



DECLARE_CLASS(MeshGmshLoader)
