add_library(engine_ecs STATIC
    systems/movementSystem.cpp
    systems/sensorsSystem.cpp
    systems/heatSourceSystem.cpp
)

target_include_directories(engine_ecs
    PUBLIC ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(engine_ecs
    PUBLIC engine_core
)

simengine_configure_target(engine_ecs)
