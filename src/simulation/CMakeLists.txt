add_library(simulation STATIC
    world.cpp
    simulation.cpp
    pipeline.cpp
)

add_library(commands
    commands/commandManager.cpp
)

target_include_directories(simulation
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(simulation
    PUBLIC  engine_core engine_resources engine_render
    PRIVATE engine_options engine_warnings
)

