add_library(engine_render STATIC
    render.cpp
)

target_include_directories(engine_render
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(engine_render
    PUBLIC engine_core
    PRIVATE engine_options engine_warnings
    PUBLIC raygui
)
