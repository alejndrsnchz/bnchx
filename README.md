# Airbot Simulator
Airbot is a modular robotics simulation environment, designed to develop and test the airbot project without requiring the physical hardware.
The project originally started after I temporarily lost access to the Arduino-based robot, allowing development of the software stack to continue
while also serving as a platform to experiment with software architecture and engine design.

## Requirements

- CMake >= 3.26
- C++20 compiler
- Git

## Instalation 
Currently developed and tested on a Archlinux environment. Windows support is expected but has not been fully tested and validated yet (quick test on Clion).

### Cloning repo
`git clone --recursive https://github.com/alejndrsnchz/AirbotSimulator`

## Usage
You could build it in two different ways

1. Cmake

```
cmake --preset dev
cmake --build --preset dev
./build/dev/bin/simulator
```

2. Built-in run.sh

```
chmod +x run.sh
./run.sh build
./run.sh run
```

On run should look like:
![simulator.png](screenshots/Simulator.png)

## There are 3 main modules living on this project
## 1. Core
Core is where the main engine lives, and contains:
- ECS
- Registry
- ComponentStorage
- Render

## 2. Editor
Editor is the tool used to visually interact with the ECS, it allows easy manipulation of ECS API, (through the public World API). At this moment there are 2 implementations.
- Imgui (The default editor, pending refactorization)
- Raygui (Optional but due to migration to imgui its no longer maintained)

## 3. Simulation
Simulation represents the application domain. It owns the World abstraction, orchestrates the systems pipeline and exposes a safe public API over the underlying ECS.

## Features

- Static Entity Component System
- Modular architecture
- World public API
- Dear ImGui editor
- raylib renderer
- Modern CMake build system
- Cross-platform design
- Entity inspection
- Component editing
## Goals

- Decouple simulation from rendering
- Keep the ECS renderer-agnostic
- Provide an editor for inspecting and modifying entities
- Simulate the Airbot robotics platform without physical hardware
- Provide a development environment for Airbot without physical hardware.
## Project Status

The project is under active development.
Current work focuses on:

- Modular architecture
- Dear ImGui migration
- Editor improvements
- Renderer decoupling
