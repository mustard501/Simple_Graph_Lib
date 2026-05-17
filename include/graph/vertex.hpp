#pragma once
#include <string>
#include <unordered_map>
#include <optional>
#include <sstream>
#include <iostream>

class Vertex {
public:
    // 构造函数
    explicit Vertex(int id) : id_(id) {}
    Vertex(int id, const std::unordered_map<std::string,std::string>& attrs)
        : id_(id), attributes_(attrs) {}

    // 访问 id
    int getId() const noexcept { return id_; }

    // 设置属性 (key-value 字符串)
    void setAttr(const std::string& key, const std::string& value) {
        attributes_[key] = value;
    }

    // 获取属性（可选返回值）
    std::optional<std::string> getAttr(const std::string& key) const {
        auto it = attributes_.find(key);
        if(it != attributes_.end())
            return it->second;
        return std::nullopt;
    }

    // 检查是否有某属性
    bool hasAttr(const std::string& key) const {
        return attributes_.find(key) != attributes_.end();
    }

    // 转字符串（类似 toString）
    std::string toString() const {
        std::ostringstream oss;
        oss << "Vertex(" << id_;
        if(!attributes_.empty()) {
            oss << ", attrs={";
            bool first = true;
            for (const auto& kv : attributes_) {
                if(!first) oss << ", ";
                oss << kv.first << ":" << kv.second;
                first = false;
            }
            oss << "}";
        }
        oss << ")";
        return oss.str();
    }

    // 输出流重载
    friend std::ostream& operator<<(std::ostream& os, const Vertex& v) {
        return os << v.toString();
    }

private:
    int id_;
    std::unordered_map<std::string,std::string> attributes_;
};
