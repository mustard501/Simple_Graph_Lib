#include "graph/edge.hpp"
#include <iostream>

int main() {
    // 创建一条无向边 (id=0, u=1, v=2)
    Edge e1(0, 1, 2);

    // 设置权重与属性
    e1.setWeight(2.5);
    e1.setAttr("color", "blue");

    // 打印信息
    std::cout << e1 << std::endl;

    // 获取属性
    if (auto c = e1.getAttr("color")) {
        std::cout << "Edge color: " << *c << std::endl;
    }

    // 创建另一条边
    Edge e2(1, 2, 1, 2.5, false);

    std::cout << "e1 isSame e2? " << (e1.isSame(e2) ? "yes" : "no") << std::endl;

    return 0;
}
