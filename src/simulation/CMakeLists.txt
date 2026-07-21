add_library(simulation STATIC
    world.cpp
    simulation.cpp
    pipeline.cpp
)

target_include_directories(simulation
    PUBLIC ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(simulation
    PUBLIC
        engine_core
    PRIVATE
        engine_ecs
)

simengine_configure_target(simulation)

if(SIMENGINE_BUILD_EDITOR)
    add_library(commands
        commands/commandManager.cpp
    )

    target_include_directories(commands
        PUBLIC ${PROJECT_SOURCE_DIR}/src
    )

    target_link_libraries(commands
        PUBLIC simulation
    )

    simengine_configure_target(commands)
endif()
