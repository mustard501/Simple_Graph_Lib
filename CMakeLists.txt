cmake_minimum_required(VERSION 3.14)
project(GraphProject LANGUAGES CXX)

# 默认 C++17，可切换成 20
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 头文件路径
include_directories(${CMAKE_SOURCE_DIR}/include)

# 静态库/共享库 target（把 src 里的代码统一编译成库）
file(GLOB_RECURSE GRAPH_SRC CONFIGURE_DEPENDS src/*.cpp)
add_library(graphlib ${GRAPH_SRC})
target_include_directories(graphlib PUBLIC include)

# 示例程序（单独可执行文件）

add_executable(vertex_demo examples/structure/vertex_demo.cpp)
target_link_libraries(vertex_demo PRIVATE graphlib)

add_executable(edge_demo examples/structure/edge_demo.cpp)
target_link_libraries(edge_demo PRIVATE graphlib)

add_executable(undirected_graph_demo examples/structure/undirected_graph_demo.cpp)
target_link_libraries(undirected_graph_demo PRIVATE graphlib)

add_executable(dynamic_graph_demo examples/structure/dynamic_graph_demo.cpp)
target_link_libraries(dynamic_graph_demo PRIVATE graphlib)

add_executable(graph_utils_demo examples/structure/graph_utils_demo.cpp)
target_link_libraries(graph_utils_demo PRIVATE graphlib)

add_executable(algorithm_demo examples/algo/algorithm_demo.cpp)
target_link_libraries(algorithm_demo PRIVATE graphlib)