add_library(editor STATIC
    editor.cpp
    layout.cpp
    imgui/imguiEditor.cpp
)

target_include_directories(editor
    PUBLIC ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(editor
    PRIVATE
        engine_ecs
        simulation
        commands
        rlimgui
)

simengine_configure_target(editor)
