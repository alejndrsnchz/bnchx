#pragma once
#include <simulation/world.h>
#include <raylib.h>

namespace AirbotSimulator::Editor {

void drawComponentSummary(
    Simulation::World_t& world,
    ECS::Entity_t entity,
    Rectangle bounds,
    Vector2& scroll
);

}  // namespace AirbotSimulator::Editor
