cmake_minimum_required(VERSION 3.16)
project(SimEngine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS_DEBUG "-O0 -g")

add_library(render
    src/render/render.cpp
)

#add_library(core
#    core/componentStorage.cpp
#    core/registry.cpp
#)

add_library(editor
    src/editor/editor.cpp
)

add_library(ecs
    src/ecs/systems/movementSystem.cpp
)

add_executable(simulator
    src/main.cpp
)

find_package(raylib REQUIRED)

target_link_libraries(simulator
    raylib
    render
    ecs
    editor
)
