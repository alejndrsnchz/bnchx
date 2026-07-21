#pragma once
#include <raylib.h>
#include <simulation/world.h>
#include <editor/layout.h>

namespace AirbotSimulator::Editor {

struct Hierarchy {
    void update(Simulation::World_t &world, Layout_t layout);

private:
    Vector2 scroll{};
};

}  // namespace AirbotSimulator::Editor
