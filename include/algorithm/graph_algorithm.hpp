#pragma once
#include "graph/graph.hpp"
#include <string>
#include <memory>
#include <unordered_map>
#include <set>
#include <variant>


struct AlgorithmResult {
    std::unordered_map<std::string, std::variant<int, bool, double, std::string,
                                                 std::vector<int>, std::vector<std::vector<int>>>> data;

    template <typename T>
    void set(const std::string& key, const T& value) {
        data[key] = value;
    }

    template <typename T>
    T get(const std::string& key) const {
        return std::get<T>(data.at(key));
    }
};


class GraphAlgorithm {
public:
    virtual ~GraphAlgorithm() = default;

    virtual AlgorithmResult run(const Graph& g) = 0;

    /// 算法名称（用于调试或注册系统）
    virtual std::string name() const = 0;
};
