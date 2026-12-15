cmake_minimum_required(VERSION 4.4)

project(AOC LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB day_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/2026/day[0-9][0-9]/main.cpp")
foreach(day_source IN LISTS day_sources)
    get_filename_component(day_dir "${day_source}" DIRECTORY)
    get_filename_component(day_name "${day_dir}" NAME)
    add_executable("${day_name}" "${day_source}")
endforeach()
