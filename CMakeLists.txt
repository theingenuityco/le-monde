cmake_minimum_required(VERSION 3.15)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES 
    src/main.cpp 
    src/ball.cpp 
    src/world.cpp 
    src/wall.cpp
    src/entities/creature.cpp
    src/entities/piki.cpp)

set(PROJECT_NAME le_monde)
project(${PROJECT_NAME})

add_subdirectory(libs/libneatga)
add_subdirectory(libs/libgame)

add_executable(${PROJECT_NAME} ${SOURCES})
target_include_directories(${PROJECT_NAME} PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/libgame/src
)

target_link_libraries(${PROJECT_NAME} PUBLIC neat_ga)
target_link_libraries(${PROJECT_NAME} PUBLIC le_monde_game)

