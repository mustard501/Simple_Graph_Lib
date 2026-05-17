#include "graph/undirected_graph.hpp"
#include "utils/graph_utils.hpp"
#include <iostream>

int main() {
    UndirectedAdjListGraph g1, g2;
    for (int i = 0; i < 4; ++i) {
        g1.addVertex();
        g2.addVertex();
    }

    // 图1: (0,1), (1,2), (2,3)
    g1.addEdge(0,1);
    g1.addEdge(1,2);
    g1.addEdge(2,3);


    // 图2: (0,1), (2,3), (0,3)
    g2.addEdge(0,1);
    g2.addEdge(2,3);
    g2.addEdge(0,3);

    auto [inter, uni] = GraphUtils::edgeSetStats(g1, g2);
    std::cout << "Intersection size = " << inter << std::endl;
    std::cout << "Union size = " << uni << std::endl;
}
