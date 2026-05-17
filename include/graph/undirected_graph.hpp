#pragma once
#include "graph/graph.hpp"
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <stdexcept>

class UndirectedAdjListGraph : public Graph {
public:
    UndirectedAdjListGraph() = default;
    ~UndirectedAdjListGraph() override = default;

    // 添加顶点
    int addVertex() override {
        int id = static_cast<int>(vertices_.size());
        vertices_.emplace_back(id);
        adj_.emplace_back();  // 为新顶点创建空邻接表
        return id;
    }

    // 添加边（无向）
    int addEdge(int u, int v, double w = 1.0) override {
        if (u < 0 || v < 0 || u >= numVertices() || v >= numVertices())
            throw std::out_of_range("addEdge(): invalid vertex id");

        int id = static_cast<int>(edges_.size());
        edges_.emplace_back(id, u, v, w, false);

        adj_[u].push_back(id);
        if (u != v) adj_[v].push_back(id); // 避免自环重复，但是会影响degree()函数的返回值
        return id;
    }

    // 顶点度数
    int degree(int v) const override {
        if (v < 0 || v >= numVertices())
            throw std::out_of_range("degree(): invalid vertex id");
        return static_cast<int>(adj_[v].size());
    }

    // 邻居查询
    std::vector<int> neighbors(int v) const override {
        if (v < 0 || v >= numVertices())
            throw std::out_of_range("neighbors(): invalid vertex id");

        std::vector<int> result;
        for (int eid : adj_[v]) {
            const Edge& e = edges_[eid];
            int other = (e.getU() == v ? e.getV() : e.getU());
            //默认顶点的邻居不包含自己
            if(other != v){    
                result.push_back(other);
            }
        }
        return result;
    }

    // 点导出子图操作

    std::unique_ptr<Graph> subgraph_by_vertices(const std::vector<int>& vertices) const override {
        // 映射原id -> 新id
        std::unordered_map<int, int> id_map;
        std::unordered_set<int> seen;
        auto sub = std::make_unique<UndirectedAdjListGraph>();

        for (int vid : vertices) {
            if (vid < 0 || vid >= numVertices()) {
                // 抛出异常，提示输入存在非法顶点
                throw std::out_of_range("subgraph_by_vertices(): invalid vertex id in input");
            }
            if (seen.insert(vid).second) { // 插入成功，表示vid之前没有插入过
                int new_id = sub->addVertex();
                id_map[vid] = new_id;
            }
        }

        // 遍历边，若两端都在Vt，则加入子图
        for (const auto& e : edges_) {
            if (id_map.count(e.getU()) && id_map.count(e.getV())) {
                sub->addEdge(id_map[e.getU()], id_map[e.getV()], e.getWeight());
            }
        }
        return sub;
    }

    // 边导出子图

    std::unique_ptr<Graph> subgraph_by_edges(const std::vector<int>& edges) const override {
        auto sub = std::make_unique<UndirectedAdjListGraph>();
        std::unordered_map<int, int> id_map;
        // 收集需要的顶点
        for (int eid : edges) {
            if (eid < 0 || eid >= numEdges()) continue;
            const auto& e = getEdge(eid);
            if (!id_map.count(e.getU()))
                id_map[e.getU()] = sub->addVertex();
            if (!id_map.count(e.getV()))
                id_map[e.getV()] = sub->addVertex();
        }

        // 添加边
        for (int eid : edges) {
            if (eid < 0 || eid >= numEdges()) continue;
            const auto& e = getEdge(eid);
            sub->addEdge(id_map[e.getU()], id_map[e.getV()], e.getWeight());
        }
        return sub;
    }

    // 补图操作
    std::unique_ptr<Graph> complement() const {
        auto comp = std::make_unique<UndirectedAdjListGraph>();
        int n = numVertices();
        // 创建相同数量的顶点
        for (int i = 0; i < n; ++i)
            comp->addVertex();
        // 构建一个邻接矩阵（快速查边）
        std::vector<std::vector<bool>> hasEdge(n, std::vector<bool>(n, false));
        for (const auto& e : edges_) {
            hasEdge[e.getU()][e.getV()] = true;
            hasEdge[e.getV()][e.getU()] = true;
        }
        // 添加互补边
        for (int u = 0; u < n; ++u) {
            for (int v = u + 1; v < n; ++v) {
                if (!hasEdge[u][v]) {
                    comp->addEdge(u, v);
                }
            }
        }
        return comp;
    }

private:
    std::vector<std::vector<int>> adj_; // 邻接表，存储“边id列表”
};
