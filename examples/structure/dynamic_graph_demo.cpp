#include "graph/dynamic_graph.hpp"
#include <iostream>

int main() {
    DynamicGraph g;
    for (int i = 0; i < 4; ++i) g.addVertex();

    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 3);

    std::cout << "Initial edges:\n";
    for (int eid : g.getEdgeIds()) 
        std::cout << g.getEdge(eid) << std::endl;

    // 删除边 (1,2)
    g.removeEdge(1, 2);
    std::cout << "\nAfter removing (1,2):\n";
    for (int vid : g.getVertexIds()) {
        std::cout << "Vertex " << vid << " neighbors: ";
        for (int nb : g.neighbors(vid)) std::cout << nb << " ";
        std::cout << "\n";
    }

    // 更新：删除(0,1)，并补充所有不在集合中的边
    std::vector<std::pair<int,int>> edges_to_remove = {{0,1},{0,3},{1,3}};
    g.updateEdges(edges_to_remove);

    std::cout << "\nAfter updateEdges({(0,1),(0,3),(1,3)}):\n";
    for (int vid : g.getVertexIds()) {
        std::cout << "Vertex " << vid << " neighbors: ";
        for (int nb : g.neighbors(vid)) std::cout << nb << " ";
        std::cout << "\n";
    }

    // 补图

    auto comp = g.complement();
    std::cout << "Initial edges:\n";
    for (int eid : comp->getEdgeIds()) 
        std::cout << comp->getEdge(eid) << std::endl;

    return 0;
}
