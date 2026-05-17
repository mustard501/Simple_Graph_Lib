#pragma once
#include "graph/graph.hpp"
#include <unordered_set>
#include <utility>
#include <stdexcept>

namespace GraphUtils {

struct pair_hash {
    size_t operator()(const std::pair<int,int>& p) const noexcept {
        return std::hash<int>()(p.first * 1315423911 ^ p.second);
    }
};

// 工具1：计算两个图的边集交与并的大小
std::pair<int,int> edgeSetStats(const Graph& g1, const Graph& g2) {
    std::unordered_set<std::pair<int,int>, pair_hash> set1, set2;

    // 读取第一个图的边集
    for (int eid : g1.getEdgeIds()) {
        const Edge& e = g1.getEdge(eid);
        int u = e.getU(), v = e.getV();
        if (u > v) std::swap(u, v);
        set1.insert({u, v});
    }

    // 读取第二个图的边集
    for (int eid : g2.getEdgeIds()) {
        const Edge& e = g2.getEdge(eid);
        int u = e.getU(), v = e.getV();
        if (u > v) std::swap(u, v);
        set2.insert({u, v});
    }

    // 计算交集大小
    int inter = 0;
    for (const auto& edge : set1) {
        if (set2.count(edge)) inter++;
    }

    // 计算并集大小
    int uni = static_cast<int>(set1.size() + set2.size() - inter);

    return {inter, uni};
}

} // namespace GraphUtils
