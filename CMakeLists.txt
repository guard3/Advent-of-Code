cmake_minimum_required(VERSION 4.4)

# CMake 4.4 requires this opt-in before C++ toolchain detection.
set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "f35a9ac6-8463-4d38-8eec-5d6008153e7d")
project(AOC LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(AOC 2026/day01/main.cpp)
