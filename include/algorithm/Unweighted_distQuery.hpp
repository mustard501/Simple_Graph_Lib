#pragma once
#include "algorithm/graph_algorithm.hpp"
#include <queue>
#include <climits>
#include <stdexcept>

//查询顶点对(s,t)之间的 无权 最短距离

class Unweighted_distQuery : public GraphAlgorithm {
public:
    Unweighted_distQuery(int source, int target) : s_(source), t_(target) {}

    AlgorithmResult run(const Graph& g) override {
        int n = g.numVertices();
        if (s_ < 0 || t_ < 0 || s_ >= n || t_ >= n)
            throw std::out_of_range("Invalid source or target vertex");

        std::vector<int> dist(n, INT_MAX);
        std::queue<int> q;

        dist[s_] = 0;
        q.push(s_);

        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : g.neighbors(u)) {
                if (dist[v] == INT_MAX) {
                    dist[v] = dist[u] + 1;
                    q.push(v);
                }
            }
        }

        AlgorithmResult res;
        if (dist[t_] == INT_MAX)
            res.set("distance", -1);  // 不连通
        else
            res.set("distance", dist[t_]);
        res.set("distances", dist);
        return res;
    }

    std::string name() const override { return "Unweighted_distQuery"; }

private:
    int s_, t_;
};
