cmake_minimum_required(VERSION 3.15)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(RaylibNs)

find_package(raylib CONFIG REQUIRED)

# # raylib namespace
add_library(raylibns SHARED raylib.cpp)
target_include_directories(raylibns PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(raylibns PRIVATE raylib)
