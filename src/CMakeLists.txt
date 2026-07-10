add_subdirectory(engine)

add_subdirectory(simulation)

if(SIMENGINE_BUILD_EDITOR)
    add_subdirectory(utils)
    add_subdirectory(editor)
endif()

# -----------------------
# App (entrypoint)
# -----------------------
if(SIMENGINE_BUILD_APP)
    add_subdirectory(app)
endif()
