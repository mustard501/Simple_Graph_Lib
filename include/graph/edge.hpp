#pragma once
#include <string>
#include <unordered_map>
#include <optional>
#include <sstream>
#include <iostream>

class Edge{
public:
    //构造函数
    Edge(int id, int u, int v, double weight=1.0, bool directed=false)
        : id_(id), u_(u), v_(v),weight_(weight), directed_(directed) {}
    
    //访问id
    int getId() const noexcept { return id_; }
    //访问u，v，weight，directed
    int getU() const noexcept { return u_; }
    int getV() const noexcept { return v_; }
    double getWeight() const noexcept { return weight_; }
    bool isDirected() const noexcept { return directed_; }

    //修改权重
    void setWeight(double w) noexcept { weight_ = w; }
    //设置属性（key-value 字符串）
    void setAttr(const std::string& key, const std::string& value){
        attributes_[key] = value;
    }
    // 获取属性（可选返回值）
    std::optional<std::string> getAttr(const std::string& key) const {
        auto it = attributes_.find(key);
        if(it != attributes_.end())
            return it->second;
        return std::nullopt;
    }
    //查询属性
    bool hasAttr(const std::string& key) const {
        return attributes_.find(key) != attributes_.end();
    }
    //比较是否同一条边
    bool isSame(const Edge& other) const noexcept {
        if(directed_ != other.directed_) return false;
        if(directed_){
            return (u_ == other.u_ && v_ == other.v_);
        } else{
            return ((u_ == other.u_ && v_ == other.v_) ||
                    (u_ == other.v_ && v_ == other.u_));
        }
    }
    // 转字符串
    std::string toString() const {
        std::ostringstream oss;
        oss << "Edge(" << id_ << ": " << u_
            << (directed_ ? "->" : "--") << v_;
        oss << ", w=" << weight_;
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

    //输出流重载
    friend std::ostream& operator<<(std::ostream& os, const Edge& e) {
        return os << e.toString();
    }

private:
    int id_;
    int u_,v_;
    double weight_;
    bool directed_;
    std::unordered_map<std::string,std::string> attributes_;
};