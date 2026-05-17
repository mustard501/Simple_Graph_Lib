#include "graph/undirected_graph.hpp"
#include "algorithm/Unweighted_distQuery.hpp"
#include "algorithm/Articulation_point.hpp"
#include "algorithm/Bipartite_graph.hpp"
#include <iostream>
#include <memory>

int main() {
    // 构造图
    UndirectedAdjListGraph g;
    for (int i = 0; i < 9; ++i) g.addVertex();
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 3);
    g.addEdge(3, 4);
    g.addEdge(4, 5);
    g.addEdge(6, 7);
    g.addEdge(7, 8);

    // 1.通过多态接口运行 BFS 算法
    std::unique_ptr<GraphAlgorithm> algo1 = std::make_unique<Unweighted_distQuery>(0, 5);
    AlgorithmResult result1 = algo1->run(g);

    // 输出结果
    std::cout << algo1->name() << " result:\n";
    std::cout << "Distance(0,5) = " << result1.get<int>("distance") << "\n";

    std::vector<int> dist = result1.get<std::vector<int>>("distances");
    std::cout << "All distances: ";
    for (int d : dist) {
        if(d == INT_MAX) {
            std::cout << "No path! ";
            continue;
        }
        std::cout << d << " ";
    }std::cout << std::endl << std::endl;

    // 2.通过多态接口运行 Tarjan 算法

    std::unique_ptr<GraphAlgorithm> algo2 = std::make_unique<Articulation_point>();
    AlgorithmResult result2 = algo2->run(g);

    std::cout << algo2->name() << " result:\n";
    std::cout << "Count: " << result2.get<int>("count") << "\n";

    std::vector<int> aps = result2.get<std::vector<int>>("articulation_points");
    std::cout << "Articulation Points: ";
    for (int v : aps) std::cout << v << " ";
    std::cout << std::endl << std::endl;

    // 3.通过多态接口运行 Bipartite Graph 判定算法

    std::unique_ptr<GraphAlgorithm> algo3 = std::make_unique<Bipartite_graph>();
    AlgorithmResult result3 = algo3->run(g);
    std::cout << algo3->name() << " result:\n";
    std::cout << "Is g a Bipartite Graph? " << std::boolalpha << result3.get<bool>("isBipartiteGraph");
    std::cout << std::endl;
    if(result3.get<bool>("isBipartiteGraph")){
        std::vector<int> verSet1 = result3.get<std::vector<int>>("part1");
        std::vector<int> verSet2 = result3.get<std::vector<int>>("part2");
        std::cout << "part1: ";
        for (int v : verSet1) std::cout << v << " ";
        std::cout << std::endl;
        std::cout << "part2: ";
        for (int v : verSet2) std::cout << v << " ";
        std::cout << std::endl;
    }

    return 0;
}
