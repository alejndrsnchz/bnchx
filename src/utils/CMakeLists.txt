add_library(engine_utils STATIC
    format.cpp
)

target_include_directories(engine_utils
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

simengine_configure_target(engine_utils)
