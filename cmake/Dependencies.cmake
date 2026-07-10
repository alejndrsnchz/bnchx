if(NOT SIMENGINE_DEPENDENCY_MODE_NORMALIZED MATCHES "^(FETCH|SYSTEM)$")
    message(FATAL_ERROR
        "SIMENGINE_DEPENDENCY_MODE must be FETCH or SYSTEM, got: "
        "${SIMENGINE_DEPENDENCY_MODE}")
endif()

if(SIMENGINE_DEPENDENCY_MODE_NORMALIZED STREQUAL "FETCH")
    include(FetchContent)

    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE
        UPDATE_DISCONNECTED TRUE
    )
    FetchContent_MakeAvailable(raylib)
else()
    if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
        message(WARNING
            "SYSTEM dependency mode is primarily supported on Linux; "
            "FETCH is recommended on ${CMAKE_SYSTEM_NAME}.")
    endif()
    find_package(raylib CONFIG REQUIRED)
    if(NOT TARGET raylib AND TARGET raylib::raylib)
        add_library(raylib ALIAS raylib::raylib)
    endif()
    if(NOT TARGET raylib)
        message(FATAL_ERROR "The system raylib package did not provide a raylib target")
    endif()
endif()

if(NOT SIMENGINE_BUILD_EDITOR)
    return()
endif()

if(SIMENGINE_EDITOR_BACKEND_NORMALIZED STREQUAL "imgui")
    include(${CMAKE_CURRENT_LIST_DIR}/DearImGui.cmake)
elseif(SIMENGINE_EDITOR_BACKEND_NORMALIZED STREQUAL "raygui")
    if(SIMENGINE_DEPENDENCY_MODE_NORMALIZED STREQUAL "FETCH")
        FetchContent_Declare(
            raygui_source
            GIT_REPOSITORY https://github.com/raysan5/raygui.git
            GIT_TAG 4.0
            GIT_SHALLOW TRUE
            UPDATE_DISCONNECTED TRUE
        )
        FetchContent_MakeAvailable(raygui_source)
        set(SIMENGINE_RAYGUI_INCLUDE_DIR "${raygui_source_SOURCE_DIR}/src")
    else()
        find_path(SIMENGINE_RAYGUI_INCLUDE_DIR raygui.h REQUIRED)
    endif()

    add_library(raygui INTERFACE)
    target_include_directories(raygui INTERFACE "${SIMENGINE_RAYGUI_INCLUDE_DIR}")
else()
    message(FATAL_ERROR "Unsupported SIMENGINE_EDITOR_BACKEND: ${SIMENGINE_EDITOR_BACKEND}")
endif()
