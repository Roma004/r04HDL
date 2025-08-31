cmake_minimum_required(VERSION 3.10)

project(parser LANGUAGES CXX)

include_directories(r04HDL/include)
include_directories(exec/include)

add_subdirectory(r04HDL)
add_subdirectory(exec)
