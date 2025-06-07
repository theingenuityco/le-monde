cmake_minimum_required(VERSION 3.15)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES 
    src/main.cpp 
    src/texture_manager.cpp
    src/ga_manager.cpp
    src/world.cpp
    src/entities/wall.cpp
    src/entities/background.cpp
    src/entities/spawner.cpp
    src/entities/tileset.cpp
    src/entities/chunk_manager.cpp
    src/entities/tile_chunk.cpp
    src/entities/tiles/tile.cpp
    src/entities/tiles/tile_dirt.cpp
    src/entities/tiles/tile_water.cpp
    src/entities/flora/flora.cpp
    src/entities/creatures/creature.cpp
    src/entities/creatures/piki.cpp
    src/gui.cpp
    src/gui/toolbar.cpp)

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

