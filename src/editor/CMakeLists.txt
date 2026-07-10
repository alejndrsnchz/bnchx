set(EDITOR_SOURCES
    editor.cpp
    layout.cpp
)

set(EDITOR_LIBRARIES
    engine_ecs
    simulation
    commands
    engine_utils
)

if(SIMENGINE_EDITOR_BACKEND_NORMALIZED STREQUAL "raygui")
    list(APPEND EDITOR_SOURCES
        raygui/rayguiEditor.cpp
        raygui/UI/GUI.cpp
        raygui/UI/componentEditors.cpp
        raygui/UI/componentSummary.cpp
        raygui/UI/panelLayout.cpp
        raygui/UI/topBar.cpp
        raygui/UI/hierarchy.cpp
        raygui/UI/inspector.cpp
        raygui/UI/viewport.cpp
        raygui/UI/log.cpp
    )
    list(APPEND EDITOR_LIBRARIES raygui)
elseif(SIMENGINE_EDITOR_BACKEND_NORMALIZED STREQUAL "imgui")
    list(APPEND EDITOR_SOURCES
        imgui/imguiEditor.cpp
    )
    list(APPEND EDITOR_LIBRARIES rlimgui)
endif()

add_library(editor STATIC
    ${EDITOR_SOURCES}
)

target_include_directories(editor
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(editor
    PRIVATE
        ${EDITOR_LIBRARIES}
)

simengine_configure_target(editor)
