add_library(engine_core STATIC
    componentStorage.cpp
)

target_include_directories(engine_core
    PUBLIC ${PROJECT_SOURCE_DIR}/src
)

simengine_configure_target(engine_core)
