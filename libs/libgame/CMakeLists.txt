cmake_minimum_required(VERSION 3.15)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(PROJECT_NAME le_monde_game)

project(${PROJECT_NAME})

# Include FetchContent for downloading external repositories
include(FetchContent)

# Fetch rlImGui from raylib-extras
FetchContent_Declare(
    rlImGui
    GIT_REPOSITORY https://github.com/raylib-extras/rlImGui.git
    GIT_TAG main
)

FetchContent_MakeAvailable(rlImGui)

set(SOURCES
    src/game.cpp
    src/entity.cpp
    src/camera.cpp
    src/coordinate.cpp
    src/debug_draw.cpp
)

find_package(raylib CONFIG REQUIRED)
find_package(box2d CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(unofficial-noise CONFIG REQUIRED)

add_library(${PROJECT_NAME} ${SOURCES})

# Create virtual include structure
target_include_directories(${PROJECT_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${rlimgui_SOURCE_DIR}  # Include rlImGui headers
)

target_link_libraries(${PROJECT_NAME} PUBLIC raylib)
target_link_libraries(${PROJECT_NAME} PUBLIC box2d::box2d)
target_link_libraries(${PROJECT_NAME} PUBLIC glfw)
target_link_libraries(${PROJECT_NAME} PUBLIC imgui::imgui)
target_link_libraries(${PROJECT_NAME} PUBLIC unofficial::noise::noise-static)

# Add rlImGui source files to our library
target_sources(${PROJECT_NAME} PRIVATE 
    ${rlimgui_SOURCE_DIR}/rlImGui.cpp
)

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
    target_link_libraries(${PROJECT_NAME} PUBLIC ${IOKIT} ${COCOA} ${OPENGL})
endif()

