add_executable(simulator
    main.cpp
)

add_custom_command(TARGET simulator POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        ${CMAKE_BINARY_DIR}/bin/assets
)

target_link_libraries(simulator
    PRIVATE
        simulation
        engine_render
        engine_resources
        raylib
)

if(SIMENGINE_BUILD_EDITOR)
    target_link_libraries(simulator PRIVATE editor)
    target_compile_definitions(simulator PRIVATE SIMENGINE_WITH_EDITOR=1)

    if(SIMENGINE_EDITOR_BACKEND_NORMALIZED STREQUAL "raygui")
        target_sources(simulator PRIVATE ../raygui_impl.c)
        target_link_libraries(simulator PRIVATE raygui)
    endif()

    if(SIMENGINE_EDITOR_BACKEND_NORMALIZED STREQUAL "raygui" AND EXISTS ${CMAKE_SOURCE_DIR}/editor.rgs)
        add_custom_command(TARGET simulator POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${CMAKE_SOURCE_DIR}/editor.rgs
                ${CMAKE_BINARY_DIR}/bin/assets/editor.rgs
        )
    endif()
else()
    target_compile_definitions(simulator PRIVATE SIMENGINE_WITH_EDITOR=0)
endif()

simengine_configure_target(simulator)
