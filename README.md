# bnchx
bnchx is a modular robotics simulation environment for developing and testing robot software without physical hardware.
Airbot, an Arduino-based robot, is the current example platform.

## Requirements

- CMake >= 3.26
- C++20 compiler
- Git

## Instalation 
Currently developed and tested on a Archlinux environment. Windows support is expected but has not been fully tested and validated yet (quick test on Clion).

### Cloning repo
`git clone --recursive https://github.com/alejndrsnchz/bnchx`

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
- Imgui (The default editor, pending refactorization)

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
- Simulate robotics platforms without physical hardware, using Airbot as an example
- Provide a hardware-independent robot software development environment.
## Project Status

The project is under active development.
Current work focuses on:

- Modular architecture
- Dear ImGui migration
- Editor improvements
- Renderer decoupling
