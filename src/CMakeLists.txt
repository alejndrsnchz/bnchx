add_subdirectory(engine)

add_subdirectory(simulation)

if(BNCHX_BUILD_EDITOR)
    add_subdirectory(editor)
endif()

# -----------------------
# App (entrypoint)
# -----------------------
if(BNCHX_BUILD_APP)
    add_subdirectory(app)
endif()
