cmake_minimum_required(VERSION 3.15)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    src/neuron.cpp
    src/link.cpp
    src/innovations.cpp
    src/mutation.cpp
    src/genome.cpp
    src/neural_net.cpp
    src/species.cpp
    src/genetic_algo.cpp
)

set(TEST_SOURCES
    src/test.cpp
    src/neuron.test.cpp
    src/link.test.cpp
    src/innovations.test.cpp
    src/mutation.test.cpp
    src/genome.test.cpp
    src/neural_net.test.cpp
    src/species.test.cpp
    src/genetic_algo.test.cpp
)

project(NeatGa)

enable_testing()

# find_package(raylib CONFIG REQUIRED)
find_package(GTest CONFIG REQUIRED)

# target_link_libraries(neuron PRIVATE raylib-ns)

# # # raylib namespace
# add_library(raylib-ns INTERFACE)
# target_include_directories(raylib-ns INTERFACE ../raylib)
# target_link_libraries(raylib-ns INTERFACE raylib)

# Tests
add_executable(NeatGaTests ${TEST_SOURCES} ${SOURCES})
target_link_libraries(NeatGaTests PRIVATE GTest::gtest_main)
# target_link_libraries(NeatGaTests PRIVATE raylib)
include(GoogleTest)
gtest_discover_tests(NeatGaTests TEST_LIST ${TEST_SOURCES})
# add_executable(LinkTests link_tests.cpp ../src/neat_ga/link.cpp)
# target_link_libraries(LinkTests PRIVATE GTest::gtest_main)
# add_test(NAME LinkTests COMMAND LinkTests)

# add_executable(InnovationsTests innovations_tests.cpp ../src/neat_ga/innovations.cpp)
# target_link_libraries(InnovationsTests PRIVATE GTest::gtest_main)
# add_test(NAME InnovationsTests COMMAND InnovationsTests)