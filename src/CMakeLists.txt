# -----------------------
# Engine modules
# -----------------------
add_subdirectory(engine/core)
add_subdirectory(engine/ecs)
add_subdirectory(engine/render)
add_subdirectory(engine/resources)

# -----------------------
# Other libraries
# -----------------------
add_subdirectory(utils)
add_subdirectory(editor)

# -----------------------
# App (entrypoint)
# -----------------------
add_subdirectory(app)
