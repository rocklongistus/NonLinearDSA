cmake_minimum_required(VERSION 3.10)
project(theTrees)

set(CMAKE_CXX_STANDARD 11)

add_executable(theTrees main.cpp inc/BinarySearchTree.h inc/AVLTree.h)
