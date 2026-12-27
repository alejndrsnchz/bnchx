add_executable(registry_component_tests
    registryComponentTests.cpp
)

target_include_directories(registry_component_tests
    PRIVATE ${PROJECT_SOURCE_DIR}/src
)

simengine_configure_target(registry_component_tests)

add_test(NAME registry_component_tests COMMAND registry_component_tests)
