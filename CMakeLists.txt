cmake_minimum_required(VERSION 3.20)

project(simengine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
# -----------------------
# Global compile config
# -----------------------
add_library(engine_options INTERFACE)
target_compile_features(engine_options INTERFACE cxx_std_20)

add_library(engine_warnings INTERFACE)
target_compile_options(engine_warnings INTERFACE -Wall -Wextra -Wpedantic)

# -----------------------
# External libs
# -----------------------
add_library(raygui INTERFACE)
target_include_directories(raygui INTERFACE external/raygui)

find_package(raylib REQUIRED)
# -----------------------
# Subdirectories
# -----------------------
add_subdirectory(src)
add_subdirectory(tests)
