#pragma once
#include <vector>
#include <memory>
#include <stdexcept>
#include "graph/vertex.hpp"
#include "graph/edge.hpp"

/**
 * 抽象基类 Graph
 * 提供图的通用接口 + 可被复用的部分实现
 */
class Graph {
public:
    Graph() = default;
    virtual ~Graph() = default;

    // 基础接口
    virtual int addVertex() {
        int id = static_cast<int>(vertices_.size());
        vertices_.emplace_back(id);
        return id;
    }

    // 纯虚函数，在派生类中实现 
    virtual int addEdge(int u, int v, double w = 1.0) = 0; 
    virtual int degree(int v) const = 0;
    virtual std::unique_ptr<Graph> subgraph_by_vertices(const std::vector<int>& vertices) const = 0;
    virtual std::unique_ptr<Graph> subgraph_by_edges(const std::vector<int>& edges) const = 0;
    virtual std::vector<int> neighbors(int v) const = 0;
    
    // 通用接口（可复用） 
    virtual int numVertices() const noexcept { 
        return static_cast<int>(vertices_.size()); 
    }
    virtual int numEdges() const noexcept { 
        return static_cast<int>(edges_.size()); 
    }

    const Vertex& getVertex(int id) const {
        if (id < 0 || id >= static_cast<int>(vertices_.size()))
            throw std::out_of_range("Vertex id out of range");
        return vertices_[id];
    }

    const Edge& getEdge(int id) const {
        if (id < 0 || id >= static_cast<int>(edges_.size()))
            throw std::out_of_range("Edge id out of range");
        return edges_[id];
    }

    std::vector<int> getVertexIds() const {
        std::vector<int> ids;
        ids.reserve(vertices_.size());
        for (const auto& v : vertices_) ids.push_back(v.getId());
        return ids;
    }

    std::vector<int> getEdgeIds() const {
        std::vector<int> ids;
        ids.reserve(edges_.size());
        for (const auto& e : edges_) ids.push_back(e.getId());
        return ids;
    }

protected:
    // 通用成员数据
    std::vector<Vertex> vertices_;
    std::vector<Edge> edges_;
};
