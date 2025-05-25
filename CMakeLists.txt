cmake_minimum_required(VERSION 3.15)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(LeMonde)

enable_testing()

find_package(raylib CONFIG REQUIRED)

add_executable(LeMonde src/main.cpp)

target_link_libraries(LeMonde PRIVATE raylib)
# target_link_libraries(LeMonde PRIVATE libneatga)

add_subdirectory(libs/libneatga)
