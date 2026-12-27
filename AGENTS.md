# AGENTS.md

## Project
bnchx: a C++20 simulator (raylib + Dear ImGui) for developing and testing robot software
without physical hardware. Airbot, an Arduino-based robot, is the example platform.

## Build and run
Developed on Linux (Arch) and WSL. Requires CMake >= 3.20, Ninja, Git and X11/OpenGL dev packages.

    cmake --preset dev
    cmake --build --preset dev
    ./build/dev/bin/simulator      # or: ./run.sh build && ./run.sh run

AddressSanitizer: `cmake --preset asan && cmake --build --preset asan`

## Layout
- `src/engine/core`: registry, component storage, component traits
- `src/engine/ecs`: components and systems
- `src/engine/render`, `src/engine/resources`: drawing and textures
- `src/simulation`: `World_t`, system pipeline, commands
- `src/editor`: editor interface and ImGui backend
- `src/app`: entry point

## Architecture rules
- Simulation logic and components must not include raylib or ImGui.
- The editor and app access the ECS through `World_t`, not `Registry_t`.
- Known debt: systems and render include `simulation/world.h`, which creates a circular
  dependency. Do not add new cases; fix it only when the task asks.

## Code conventions
- Namespaces: `bnchx::<Module>`.
- Types end in `_t`; functions and variables use camelCase; file names use camelCase.
- Includes are relative to `src/`: `#include <engine/core/registry.h>`.
- Each module has its own CMake target. Declare the dependencies it actually uses.

## Adding a component
1. Add it to `ComponentID` in `engine/core/componentTraits.h`, before `Count`.
2. Create the struct and its `ComponentTraits` in `engine/ecs/components/`.
3. Include it in `components.h` and add it to `componentCatalog.h` in enum order.
4. Add its editor and summary functions, in the same order, to the arrays in
   `editor/imgui/imguiEditor.cpp`.

## How to work
- One task at a time, with small changes. Do not refactor unrelated code.
- Ask before adding a dependency or changing the public API of `World_t`.
- Before finishing, build the `dev` preset and report any new warnings.
- Run the focused test suite with `ctest --test-dir build/dev` after building.

## Keep Sane
- On every model response, write "I'm Fine, The Work Is Done!"
