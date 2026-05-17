#pragma once
#include "graph/graph.hpp"
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <stdexcept>
#include <utility>

class DynamicGraph : public Graph {
public:
    DynamicGraph() = default;
    ~DynamicGraph() override = default;

    // -------------------- 基本操作 --------------------
    int addVertex() override {
        int id = static_cast<int>(vertices_.size());
        vertices_.emplace_back(id);
        adj_.emplace_back();
        return id;
    }

    int addEdge(int u, int v, double w = 1.0) override {
        if (u == v) throw std::invalid_argument("DynamicGraph does not allow self-loops");
        if (u < 0 || v < 0 || u >= numVertices() || v >= numVertices())
            throw std::out_of_range("Invalid vertex id");

        if (hasEdge(u, v)) return getEdgeId(u, v); // 不重复添加重边

        int id = static_cast<int>(edges_.size());
        edges_.emplace_back(id, u, v, w, false);
        adj_[u].push_back(id);
        adj_[v].push_back(id);
        edge_set_.insert(makeKey(u, v));
        return id;
    }

    int degree(int v) const override {
        if (v < 0 || v >= numVertices())
            throw std::out_of_range("Invalid vertex id");
        return static_cast<int>(adj_[v].size());
    }

    std::vector<int> neighbors(int v) const override {
        std::vector<int> result;
        for (int eid : adj_[v]) {
            const Edge& e = edges_[eid];
            int other = (e.getU() == v ? e.getV() : e.getU());
            result.push_back(other);
        }
        return result;
    }

    // -------------------- 动态操作 --------------------

    // 删除指定边（若存在）
    bool removeEdge(int u, int v) {
        auto key = makeKey(u, v);
        if (!edge_set_.count(key)) return false; // 边不存在

        // 从 edges_ 中标记删除（此处不物理移除以保持id稳定）
        for (int i = 0; i < static_cast<int>(edges_.size()); ++i) {
            if (edges_[i].isSame(Edge(-1, u, v))) {
                removed_edges_.insert(i);
            }
        }

        // 从邻接表中移除
        auto erase_from_adj = [&](int x, int y) {
            auto& nbrs = adj_[x];
            nbrs.erase(std::remove_if(nbrs.begin(), nbrs.end(),
                [&](int eid){
                    const Edge& e = edges_[eid];
                    return (e.getU() == x && e.getV() == y) || (e.getV() == x && e.getU() == y);
                }), nbrs.end());
        };
        erase_from_adj(u, v);
        erase_from_adj(v, u);
        edge_set_.erase(key);
        return true;
    }

    //对给定的边集合 edge_pairs 执行“存在则删除，不存在则添加”操作
    void updateEdges(const std::vector<std::pair<int,int>>& edge_pairs) {
        int n = numVertices();
        for (auto [u, v] : edge_pairs) {
            if (u == v) continue; // 不允许自环
            if (u > v) std::swap(u, v);
            if (u < 0 || v < 0 || u >= n || v >= n)
                throw std::out_of_range("Invalid vertex id in updateEdges");

            if (hasEdge(u, v)) {
                removeEdge(u, v);  // 存在 → 删除
            } else {
                addEdge(u, v);     // 不存在 → 添加
            }
        }
    }


    // 子图操作
    std::unique_ptr<Graph> subgraph_by_vertices(const std::vector<int>& vertices) const override {
        auto sub = std::make_unique<DynamicGraph>();
        std::unordered_map<int, int> id_map;

        for (int vid : vertices) {
            int new_id = sub->addVertex();
            id_map[vid] = new_id;
        }

        for (const auto& e : edges_) {
            if (removed_edges_.count(e.getId())) continue;
            if (id_map.count(e.getU()) && id_map.count(e.getV())) {
                sub->addEdge(id_map[e.getU()], id_map[e.getV()], e.getWeight());
            }
        }
        return sub;
    }

    std::unique_ptr<Graph> subgraph_by_edges(const std::vector<int>& edges) const override {
        auto sub = std::make_unique<DynamicGraph>();
        std::unordered_map<int, int> id_map;

        for (int eid : edges) {
            if (eid < 0 || eid >= numEdges() || removed_edges_.count(eid)) continue;
            const auto& e = getEdge(eid);
            if (!id_map.count(e.getU())) id_map[e.getU()] = sub->addVertex();
            if (!id_map.count(e.getV())) id_map[e.getV()] = sub->addVertex();
        }

        for (int eid : edges) {
            if (eid < 0 || eid >= numEdges() || removed_edges_.count(eid)) continue;
            const auto& e = getEdge(eid);
            sub->addEdge(id_map[e.getU()], id_map[e.getV()], e.getWeight());
        }

        return sub;
    }

    // 补图操作

    std::unique_ptr<Graph> complement() const {
        auto comp = std::make_unique<DynamicGraph>();
        int n = numVertices();
        // 创建相同数量的顶点
        for (int i = 0; i < n; ++i)
            comp->addVertex();
        // 添加互补边
        for (int u = 0; u < n; ++u) {
            for (int v = u + 1; v < n; ++v) {
                if (!hasEdge(u, v)) {
                    comp->addEdge(u, v);
                }
            }
        }
        return comp;
    }


private:
    // 为unordered_set准备Hash函数
    struct pair_hash {
        size_t operator()(const std::pair<int,int>& p) const noexcept {
            return std::hash<int>()(p.first * 1315423911 ^ p.second);
        }
    };

    static std::pair<int,int> makeKey(int u, int v) {
        if (u > v) std::swap(u, v);
        return {u, v};
    }

    bool hasEdge(int u, int v) const {
        return edge_set_.count(makeKey(u, v)) > 0;
    }

    int getEdgeId(int u, int v) const {
        for (int i = 0; i < static_cast<int>(edges_.size()); ++i)
            if (!removed_edges_.count(i) && edges_[i].isSame(Edge(-1, u, v)))
                return i;
        return -1;
    }

    std::vector<std::vector<int>> adj_;
    std::unordered_set<std::pair<int,int>, pair_hash> edge_set_;  // 快速判断边存在性
    std::unordered_set<int> removed_edges_;  // 标记被删除的边
};
