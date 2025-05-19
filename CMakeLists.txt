cmake_minimum_required(VERSION 3.15)

project(LeMonde)

enable_testing()

find_package(fmt CONFIG REQUIRED)
find_package(raylib CONFIG REQUIRED)
find_package(GTest CONFIG REQUIRED)

# Main
add_executable(LeMonde src/main.cpp)
target_link_libraries(LeMonde PRIVATE fmt::fmt)
target_link_libraries(LeMonde PRIVATE raylib)

# Tests
add_subdirectory(tests)
