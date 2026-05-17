#pragma once
#include "algorithm/graph_algorithm.hpp"
#include <vector>
#include <iostream>
#include <algorithm>
#include <unordered_set>

//查询顶点对(s,t)之间的 无权 最短距离

class Articulation_point : public GraphAlgorithm {
public:

    AlgorithmResult run(const Graph& g) override {
        int n = g.numVertices();
        

        std::vector<bool> visited(n, false);
        std::vector<int> d(n, -1);
        std::vector<int> low(n, -1);
        std::vector<int> parent(n, -1);
        std::vector<int> chi(n, 0);
        std::unordered_set<int> arpnt;

        int tim = 0;

        for(int u : g.getVertexIds()){
            if(visited[u] == false){
                dfs(g, u, visited, d, low, parent, chi, arpnt, tim);
            }
        }

        // 打包结果
        std::vector<int> result(arpnt.begin(), arpnt.end());
        std::sort(result.begin(), result.end());

        AlgorithmResult res;
        res.set("articulation_points", result);
        res.set("count", static_cast<int>(result.size()));
        return res;
    }

    std::string name() const override { return "Articulation_point"; }

private:
    void dfs(const Graph& g, int u, 
        std::vector<bool>& visited, 
        std::vector<int>& d,
        std::vector<int>& low,
        std::vector<int>& parent,
        std::vector<int>& chi,
        std::unordered_set<int>& arpnt,
        int& tim){
        
        tim++;
        d[u] = tim;
        low[u] = d[u];
        visited[u] = true;
        for(int v : g.neighbors(u)){
            if(visited[v] == false){
                parent[v] = u;
                chi[u]++;
                dfs(g, v, visited, d, low, parent, chi, arpnt, tim);
                low[u] = std::min(low[u], low[v]);
                if(parent[u] == -1 && chi[u] >= 2){
                    arpnt.insert(u);
                } else if(parent[u] != -1 && low[v] >= d[u]){
                    arpnt.insert(u);
                }
            } else if(v != parent[u]){
                low[u] = std::min(low[u], d[v]);
            }
        }
    }
};
