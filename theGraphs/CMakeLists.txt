cmake_minimum_required(VERSION 3.10)
project(theGraphs)

set(CMAKE_CXX_STANDARD 17)

add_executable(theGraphs main.cpp inc/DirectedGraphs.h src/DirectedGraphs.cpp)
