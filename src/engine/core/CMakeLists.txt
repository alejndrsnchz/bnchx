add_library(engine_core STATIC
    componentStorage.cpp
    registry.cpp
)

target_include_directories(engine_core
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(engine_core
    PRIVATE engine_options engine_warnings
)
