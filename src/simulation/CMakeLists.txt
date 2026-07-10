add_library(simulation STATIC
    world.cpp
    simulation.cpp
    pipeline.cpp
)

target_include_directories(simulation
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(simulation
    PUBLIC
        engine_core
        raylib
    PRIVATE
        engine_ecs
        engine_render
        engine_resources
)

simengine_configure_target(simulation)

if(SIMENGINE_BUILD_EDITOR)
    add_library(commands
        commands/commandManager.cpp
    )

    target_include_directories(commands
        PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/commands
    )

    target_link_libraries(commands
        PUBLIC simulation
    )

    simengine_configure_target(commands)
endif()
