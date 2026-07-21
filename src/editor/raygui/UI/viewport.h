#pragma once
#include <simulation/world.h>
#include <editor/layout.h>

namespace AirbotSimulator::Editor {

struct Viewport {
    void update(Simulation::World_t &world, Layout_t layout);
};

}  // namespace AirbotSimulator::Editor
