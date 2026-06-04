add_library(editor STATIC
    editor.cpp
    UI/GUI.cpp
)

target_include_directories(editor
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(editor
    PUBLIC
        engine_core
        engine_ecs
        engine_render
    PRIVATE
        simulation
        commands
        engine_utils
        raygui
        engine_options
        engine_warnings
)
