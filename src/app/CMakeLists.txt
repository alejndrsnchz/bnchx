add_executable(simulator
    main.cpp
    ../raygui_impl.c
)
add_custom_command(TARGET simulator POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        ${CMAKE_BINARY_DIR}/bin/assets
)

target_link_libraries(simulator
    PRIVATE
    simulation
    engine_resources
    raylib
    raygui
    editor
)
