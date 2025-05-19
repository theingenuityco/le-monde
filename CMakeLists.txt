cmake_minimum_required(VERSION 3.10)

project(LeMonde)

find_package(fmt CONFIG REQUIRED)

add_executable(LeMonde src/main.cpp)

target_link_libraries(LeMonde PRIVATE fmt::fmt)
target_link_libraries(LeMonde PRIVATE raylib)
target_link_libraries(LeMonde PRIVATE gtest_main)
