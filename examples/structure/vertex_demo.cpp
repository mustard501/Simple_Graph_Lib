#include "graph/vertex.hpp"
#include <iostream>

int main() {
    Vertex v1(1);
    v1.setAttr("color", "red");
    v1.setAttr("dist", "0");

    std::cout << v1 << std::endl;

    if (auto dist = v1.getAttr("dist")) {
        std::cout << "Distance = " << *dist << std::endl;
    }

    std::cout << "Has 'visited'? " 
              << (v1.hasAttr("visited") ? "yes" : "no") 
              << std::endl;

    return 0;
}
