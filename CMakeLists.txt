cmake_minimum_required(VERSION 3.15)

project(graph)

add_executable(graph test.cpp)

target_include_directories(graph PUBLIC .)