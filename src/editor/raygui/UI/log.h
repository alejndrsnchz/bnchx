#pragma once
#include <raylib.h>
#include <simulation/world.h>
#include <editor/layout.h>

namespace AirbotSimulator::Editor {

struct Log{
    void update(Simulation::World_t &world, Layout_t layout, ECS::Entity_t selected);

private:
    Vector2 scroll{};
};

}  // namespace AirbotSimulator::Editor
