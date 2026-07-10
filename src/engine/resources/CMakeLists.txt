add_library(engine_resources STATIC
    resourceManager.cpp
)
target_include_directories(engine_resources
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(engine_resources
    PUBLIC raylib
)

simengine_configure_target(engine_resources)
