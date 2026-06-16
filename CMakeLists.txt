cmake_minimum_required(VERSION 3.20)
project(sandbox)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_executable(sandbox sandbox.cpp
    cpuFunctions.h
    cpuFunctions.cpp
    ramFunctions.h
    ramFunctions.cpp)