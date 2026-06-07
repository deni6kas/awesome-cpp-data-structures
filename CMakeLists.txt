cmake_minimum_required(VERSION 3.16)
project(awesome_cpp_data_structures LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(BST BST.cpp)
add_executable(OrderStatisticBST OrderStatisticBST.cpp)
add_executable(Treap Treap.cpp)
add_library(DSU STATIC DSU.cpp)
add_executable(Trie Trie.cpp)
add_executable(Bor Bor.cpp)
