cmake_minimum_required(VERSION 3.10)

project(LeMonde)

find_package(fmt CONFIG REQUIRED)

add_executable(Main main.cpp)

target_link_libraries(Main PRIVATE fmt::fmt)
