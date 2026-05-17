# 图论算法OOP库使用指南

## 一.目录结构

```

ps3_project/                #项目根目录
|----build/                 #CMake需要的build目录
|----examples/              #多种使用样例
|----include/               #项目头文件目录    
|----src/                   #源代码目录,在原始项目中包含一个空文件,你可以向里面添加新的.cpp程序
```

## 二.使用方法

/include/graph 目录中存放的是基本图结构的头文件,已经实现的结构包括vertex,edge,undirected_graph和dynamic_graph;

/include/utils 目录存放的是图操作工具的头文件,已经实现的包括计算两个图边集的交集和并集大小;

/include/glgorithm 目录存放的是图算法的头文件,已经实现的包括Tarjan,二分图判定,顶点对无权距离查询;

如果想使用这个库,需要编写单独的.cpp程序,各种类、操作、算法的写法可参照样例.编译后执行可执行文件即可输出结果.

## 三.编译方式

本项目采用CMake的方式编译.如果运行环境之前没有安装CMake,请先从官网下载[安装包](https://cmake.org/),并将CMake的路径加入系统环境变量(PATH).CMake的使用方法为:

```
mkdir build
cd build
cmake ..
cmake --build .
```

可以看到原始根目录下已经有 build 目录,因为项目已经预先编译好了 examples 中的demo文件,并将可执行文件
存放在 /build/Debug 下,你可以直接用"./"的方式运行demo;如果你想编写并允许新的demo,可以
在根目录下的 CMakeLists.txt 中增加新的编译路径,格式为

```
add_executable(your_file_name your_input_dir/your_file_name.cpp)

target_link_libraries(your_file_name PRIVATE graphlib)

# For example:
add_executable(algorithm_demo examples/algo/algorithm_demo.cpp)

target_link_libraries(algorithm_demo PRIVATE graphlib)

```

修改 CMakeLists.txt 后运行 "cmake --build ." 就会将可执行文件生成在 /build/Debug 目录下(和编译设置有关,有可能直接生成在 /build 目录下).如果你想在 src/ 下编写自己的.cpp程序,也可以用同样的方式编译.
