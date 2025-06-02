cmake_minimum_required(VERSION 3.15)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(PROJECT_NAME neat_ga)
project(${PROJECT_NAME})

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

enable_testing()

find_package(GTest CONFIG REQUIRED)

add_library(${PROJECT_NAME} ${SOURCES})

# Create virtual include structure
target_include_directories(${PROJECT_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Tests

set(PROJECT_TEST_NAME neat_ga_tests)

add_executable(${PROJECT_TEST_NAME} ${TEST_SOURCES} ${SOURCES})
target_link_libraries(${PROJECT_TEST_NAME} PRIVATE GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(${PROJECT_TEST_NAME} TEST_LIST ${TEST_SOURCES})
