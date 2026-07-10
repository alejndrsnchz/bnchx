set(SIMENGINE_IMGUI_SOURCE_DIR "" CACHE PATH "Existing Dear ImGui source directory")
set(SIMENGINE_RLIMGUI_SOURCE_DIR "" CACHE PATH "Existing rlImGui source directory")

if(SIMENGINE_DEPENDENCY_MODE_NORMALIZED STREQUAL "SYSTEM")
    find_package(imgui CONFIG REQUIRED)
    find_package(rlimgui CONFIG REQUIRED)

    if(NOT TARGET imgui AND TARGET imgui::imgui)
        add_library(imgui ALIAS imgui::imgui)
    endif()
    if(NOT TARGET rlimgui AND TARGET rlimgui::rlimgui)
        add_library(rlimgui ALIAS rlimgui::rlimgui)
    endif()
    if(NOT TARGET imgui OR NOT TARGET rlimgui)
        message(FATAL_ERROR
            "System ImGui packages must provide imgui and rlimgui CMake targets")
    endif()
    return()
endif()

if(SIMENGINE_IMGUI_SOURCE_DIR)
    set(imgui_SOURCE_DIR "${SIMENGINE_IMGUI_SOURCE_DIR}")
else()
    FetchContent_Declare(
        imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
        GIT_TAG docking
        GIT_SHALLOW TRUE
        UPDATE_DISCONNECTED TRUE
    )
    FetchContent_MakeAvailable(imgui)
endif()

if(SIMENGINE_RLIMGUI_SOURCE_DIR)
    set(rlimgui_SOURCE_DIR "${SIMENGINE_RLIMGUI_SOURCE_DIR}")
else()
    FetchContent_Declare(
        rlimgui
        GIT_REPOSITORY https://github.com/raylib-extras/rlImGui.git
        GIT_TAG main
        GIT_SHALLOW TRUE
        UPDATE_DISCONNECTED TRUE
    )
    FetchContent_MakeAvailable(rlimgui)
endif()

add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
)

target_include_directories(imgui
    PUBLIC
        ${imgui_SOURCE_DIR}
)

add_library(rlimgui STATIC
    ${rlimgui_SOURCE_DIR}/rlImGui.cpp
)

target_include_directories(rlimgui
    PUBLIC
        ${rlimgui_SOURCE_DIR}
)

target_link_libraries(rlimgui
    PUBLIC
        imgui
        raylib
)
