add_library(engine_utils STATIC
    format.cpp
)

target_include_directories(engine_utils
    PUBLIC ${PROJECT_SOURCE_DIR}/src
)

simengine_configure_target(engine_utils)
