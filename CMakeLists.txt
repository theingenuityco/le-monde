cmake_minimum_required(VERSION 3.15)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES 
src/main.cpp 
src/game.cpp 
src/ball.cpp 
src/world.cpp 
src/wall.cpp
src/camera.cpp)

set(PROJECT_NAME "LeMonde")
project(${PROJECT_NAME})

# enable_testing()

find_package(glfw3 CONFIG REQUIRED)
find_package(raylib CONFIG REQUIRED)
find_package(box2d CONFIG REQUIRED)

add_executable(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
target_link_libraries(${PROJECT_NAME} PRIVATE box2d::box2d)
target_link_libraries(${PROJECT_NAME} PRIVATE glfw)

# Web Configurations
if ("${PLATFORM}" STREQUAL "Web")
    # Tell Emscripten to build an example.html file.
    set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".html")
    target_link_options(${PROJECT_NAME} PUBLIC -sUSE_GLFW=3 PUBLIC --preload-file resources)
endif()

# Checks if OSX and links appropriate frameworks (Only required on MacOS)
if (APPLE)
    find_library(IOKIT IOKit REQUIRED)
    find_library(COCOA Cocoa REQUIRED)
    find_library(OPENGL OpenGL REQUIRED)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${IOKIT} ${COCOA} ${OPENGL})
endif()


# target_link_libraries(LeMonde PRIVATE libneatga)
add_subdirectory(libs/libneatga)
