add_executable(simulator
    main.cpp
    ../raygui_impl.c
)

target_link_libraries(simulator
    PRIVATE
    raylib
    raygui
    editor
)
