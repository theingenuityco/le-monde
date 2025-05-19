cmake_minimum_required(VERSION 3.15)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(LeMondeTests)

enable_testing()

find_package(raylib CONFIG REQUIRED)
find_package(gtest CONFIG REQUIRED)

# # Tests
add_executable(NeuronTests neuron_tests.cpp ../src/neat_ga/neuron.cpp)
target_link_libraries(NeuronTests PRIVATE GTest::gtest_main)
target_link_libraries(NeuronTests PRIVATE raylib)
add_test(NAME NeuronTests COMMAND NeuronTests)

add_executable(LinkTests link_tests.cpp ../src/neat_ga/link.cpp)
target_link_libraries(LinkTests PRIVATE GTest::gtest_main)
add_test(NAME LinkTests COMMAND LinkTests)

add_executable(InnovationsTests innovations_tests.cpp ../src/neat_ga/innovations.cpp)
target_link_libraries(InnovationsTests PRIVATE GTest::gtest_main)
add_test(NAME InnovationsTests COMMAND InnovationsTests)
