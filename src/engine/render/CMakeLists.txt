add_library(engine_render STATIC
    render.cpp
)

target_include_directories(engine_render
    PUBLIC ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(engine_render
    PUBLIC
        engine_core
        engine_resources
        raylib
)

simengine_configure_target(engine_render)
