cmake_minimum_required(VERSION 3.20)

project(simengine LANGUAGES C CXX)

# -----------------------
# Global output / tooling
# -----------------------
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# -----------------------
# Project options
# -----------------------
option(SIMENGINE_ENABLE_ASAN "Enable AddressSanitizer" OFF)
option(SIMENGINE_ENABLE_UBSAN "Enable UndefinedBehaviorSanitizer" OFF)
option(SIMENGINE_BUILD_EDITOR "Build editor module" ON)
option(SIMENGINE_BUILD_APP "Build main app" ON)
set(SIMENGINE_EDITOR_BACKEND "imgui" CACHE STRING "Editor backend: raygui or imgui")
set_property(CACHE SIMENGINE_EDITOR_BACKEND PROPERTY STRINGS raygui imgui)
string(TOLOWER "${SIMENGINE_EDITOR_BACKEND}" SIMENGINE_EDITOR_BACKEND_NORMALIZED)

# -----------------------
# Global compile config
# -----------------------
add_library(engine_options INTERFACE)
target_compile_features(engine_options INTERFACE cxx_std_20)

add_library(engine_warnings INTERFACE)
target_compile_options(engine_warnings INTERFACE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

function(simengine_configure_target target)
    target_link_libraries(${target}
        PRIVATE
            engine_options
            engine_warnings
    )
endfunction()

if(SIMENGINE_ENABLE_ASAN)
    target_compile_options(engine_options INTERFACE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-fsanitize=address -fno-omit-frame-pointer>
    )
    target_link_options(engine_options INTERFACE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-fsanitize=address>
    )
endif()

if(SIMENGINE_ENABLE_UBSAN)
    target_compile_options(engine_options INTERFACE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-fsanitize=undefined>
    )
    target_link_options(engine_options INTERFACE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-fsanitize=undefined>
    )
endif()

# -----------------------
# External libs
# -----------------------
add_library(raygui INTERFACE)
target_include_directories(raygui INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/external/raygui
)

find_package(raylib REQUIRED)

if(SIMENGINE_BUILD_EDITOR AND SIMENGINE_EDITOR_BACKEND_NORMALIZED STREQUAL "imgui")
    include(cmake/DearImGui.cmake)
elseif(SIMENGINE_BUILD_EDITOR AND NOT (SIMENGINE_EDITOR_BACKEND_NORMALIZED STREQUAL "raygui"))
    message(FATAL_ERROR "Unsupported SIMENGINE_EDITOR_BACKEND: ${SIMENGINE_EDITOR_BACKEND}")
endif()

# -----------------------
# Subdirectories
# -----------------------
add_subdirectory(src)
