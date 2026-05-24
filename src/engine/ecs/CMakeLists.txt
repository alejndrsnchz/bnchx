add_library(engine_ecs STATIC
    systems/movementSystem.cpp
)

target_include_directories(engine_ecs
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(engine_ecs
    PUBLIC engine_core
)
