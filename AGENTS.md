# Repository Guidelines

## Project Structure & Module Organization

The project is a C++20 simulator built with CMake. `src/app/main.cpp` is the executable entry point. Core code is split into:

- `src/engine/`: ECS, rendering, resource management, and component storage.
- `src/simulation/`: world state, simulation pipeline, and command implementations.
- `src/editor/`: editor logic and RayGUI-based UI panels.
- `src/utils/`: shared utility code.

Runtime images and fonts live in `assets/`; CMake copies them beside the built executable. The vendored RayGUI header is under `external/raygui/`. Keep generated files in `build/` and do not commit them.

## Build, Test, and Development Commands

Install CMake 3.20+, Ninja, a C++20 compiler, and raylib before building.

- `cmake --preset dev`: configure a debug development build in `build/dev`.
- `cmake --build --preset dev`: compile the editor and `simulator` executable.
- `cmake --preset runtime && cmake --build --preset runtime`: build without the editor.
- `./build/dev/bin/simulator`: run the preset-built application.
- `./run.sh build`: configure and build the canonical `dev` preset.
- `./run.sh run`: run `build/dev/bin/simulator`.
- `cmake --preset asan && cmake --build --preset asan`: build with AddressSanitizer.

There is currently no automated test target. At minimum, verify changes by building the `dev` preset and exercising the affected simulator/editor workflow.

## Coding Style & Naming Conventions

Use four-space indentation, C++20 features, and opening braces on the declaration line. Follow the existing naming patterns: lower camel case for functions and files (`createEntity`, `resourceManager.cpp`), PascalCase for component traits/types where established, and the existing `_t` suffix for primary structs such as `Registry_t`. Keep headers and implementations together within their owning module. Compile cleanly under the repository’s `-Wall -Wextra -Wpedantic` settings.

No formatter is configured; preserve nearby style and avoid unrelated formatting changes.

## Testing Guidelines

When adding tests, create a dedicated `tests/` tree, integrate it through CMake/CTest, and name cases after observable behavior. Cover ECS storage and simulation logic independently of the graphical UI where possible. Run sanitizer builds for ownership, lifecycle, or container changes.

## Commit & Pull Request Guidelines

Recent commits use short, sentence-case summaries such as `Fix structure`. Keep each commit focused and use an imperative summary describing the outcome. Pull requests should explain the behavior changed, list build/manual verification performed, link relevant issues, and include screenshots for editor or rendering changes. Do not include generated build artifacts.
# AirbotSimulator

C++20 project using CMake and Ninja.

## Project rules

- Do not change the architecture without explaining why first.
- Keep the ECS core private.
- `World` is the public runtime API.
- Do not use RTTI, `typeid`, or `std::type_index` for components.
- Use `ComponentTraits` and `ComponentMask` for component identification.
- Do not modify `assets/` or `build/`.
- Before large changes, explain the plan.
- After changes, run the build and report the result.
