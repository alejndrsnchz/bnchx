add_library(engine_core STATIC
    componentStorage.cpp
)

target_include_directories(engine_core
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

simengine_configure_target(engine_core)
