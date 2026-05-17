#include "graph/undirected_graph.hpp"
#include <iostream>

int main() {
    UndirectedAdjListGraph g;

    int v0 = g.addVertex();
    int v1 = g.addVertex();
    int v2 = g.addVertex();
    int v3 = g.addVertex();

    g.addEdge(v0, v1);
    g.addEdge(v1, v2);
    g.addEdge(v2, v3);
    g.addEdge(v3, v0);

    std::cout << "Number of vertices: " << g.numVertices() << std::endl;
    std::cout << "Number of edges: " << g.numEdges() << std::endl;

    for (int vid : g.getVertexIds()) {
        std::cout << "Vertex " << vid << " degree = " << g.degree(vid) << " neighbors: ";
        for (int nb : g.neighbors(vid))
            std::cout << nb << " ";
        std::cout << std::endl;
    }

    // 构造子图
    std::vector<int> Vt = {1, 2, 3};
    auto sub = g.subgraph_by_vertices(Vt);
    std::cout << "\nSubgraph vertex count: " << sub->numVertices()
              << ", edge count: " << sub->numEdges() << std::endl;
    for (int vid : sub->getVertexIds()) {
        std::cout << "Vertex " << vid << " degree = " << sub->degree(vid) << " neighbors: ";
        for (int nb : sub->neighbors(vid))
            std::cout << nb << " ";
        std::cout << std::endl;
    }

    // 构造补图

    auto comp = g.complement();
    std::cout << "\nComplement vertex count: " << comp->numVertices()
              << ", edge count: " << comp->numEdges() << std::endl;
    for (int vid : comp->getVertexIds()) {
        std::cout << "Vertex " << vid << " degree = " << comp->degree(vid) << " neighbors: ";
        for (int nb : comp->neighbors(vid))
            std::cout << nb << " ";
        std::cout << std::endl;
    }

    return 0;
}
