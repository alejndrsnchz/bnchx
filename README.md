# Airbot Simulator

### AirbotSimulator was born to apply all my previous knowledge and to simulate my previous project (Airbot) without the need of the physical hardware (Arduino)
### AirbotSimulation applies my C++ knowledge (cmake, modern c++ std, raylib, dear imgui)
### There are 3 main modules living on this project
# 1. Core
### Core is where the main engine lives, and contains:
    - ECS
    - Registry
    - ComponentStorage
    - Render *Could potentialy be decoupled from core to be its own separate module

# 2. Editor
### Editor its the tool used to interact visually with the ECS, it allows easy manipulation of ECS API, (from the secure wrapper exposed API World). At this moment there are 2 implementations.
    - Imgui (The default editor, pending refactorization)
    - Raygui (Optional but due to migration to imgui no more maintain)

# 3. Simulation
### Simulation is the final Module, where all the parts of the modules are used
### Simulation Exposes registry API through World, manages the systems pipeline and the Main loop.



