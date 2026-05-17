#pragma once
#include "algorithm/graph_algorithm.hpp"
#include <vector>
#include <iostream>
#include <algorithm>
#include <unordered_set>

//查询顶点对(s,t)之间的 无权 最短距离

class Bipartite_graph : public GraphAlgorithm {
public:

    AlgorithmResult run(const Graph& g) override {
        int n = g.numVertices();
        

        std::vector<bool> visited(n, false);
        std::vector<bool> color(n, false);
        bool flag = true;

        for(int u : g.getVertexIds()){
            if(flag == true && visited[u] == false){
                dfs(g, u, visited, color, flag);
            }
        }

        AlgorithmResult res;
        res.set("isBipartiteGraph", flag);
        
        if(flag == true){
            std::vector<int> verSet1, verSet2;
            for(int u=0; u < color.size(); u++){
                if(color[u]){
                    verSet1.push_back(u);
                } else{
                    verSet2.push_back(u);
                }
            }    
            res.set("part1", verSet1);
            res.set("part2", verSet2);
        } 

        return res;
    }

    std::string name() const override { return "Bipartite_graph"; }

private:
    void dfs(const Graph& g, int u, std::vector<bool>& visited, std::vector<bool>& color, bool& flag){

        visited[u] = true;
        for(int v : g.neighbors(u)){
            if(visited[v] == false){
                color[v] = true ? color[u] == false : false;
                dfs(g, v, visited, color, flag);
            } else {
                if(color[v] == color[u]){
                    flag = false;
                }
            }
        }
    }
};
