cmake_minimum_required(VERSION 3.20)
project(November)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES
        main.cpp
        compiler/*.cpp
        compiler/token/*.cpp
)

add_executable(November ${SOURCES})