#pragma once
#include <raylib.h>
#include <simulation/world.h>
#include <editor/layout.h>

#include <array>

namespace AirbotSimulator::Editor {

struct Inspector {
    void update(Simulation::World_t &world, Layout_t layout, ECS::Entity_t selected);

private:
    ECS::Entity_t inspectedEntity = 0;
    std::array<bool, static_cast<std::size_t>(ECS::ComponentID::Count)> componentOpen{};
    Vector2 summaryScroll{};
};

}  // namespace AirbotSimulator::Editor
