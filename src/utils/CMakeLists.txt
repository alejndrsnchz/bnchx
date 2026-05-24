add_library(engine_utils STATIC
    format.cpp
)

target_include_directories(engine_utils
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(engine_utils
    PRIVATE engine_options engine_warnings
)
