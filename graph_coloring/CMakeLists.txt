cmake_minimum_required(VERSION 3.16)

project(graph_visualizer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.0 REQUIRED COMPONENTS Widgets)

add_executable(graph_visualizer
    main.cpp
    mainwindow.cpp
    mainwindow.h
    node.cpp
    node.h
    edge.cpp
    edge.h
    algorithms.h
    algorithms.cpp
)

target_link_libraries(graph_visualizer PRIVATE Qt6::Widgets highs::highs)



set(FAST_BUILD ON CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_EXTRAS_LIB OFF CACHE BOOL "" FORCE)
set(BUILD_CXX_EXE OFF CACHE BOOL "" FORCE)
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_CXX_EXAMPLE OFF CACHE BOOL "" FORCE)

add_subdirectory(third_party/HiGHS)
