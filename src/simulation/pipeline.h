#pragma once
#include <simulation/world.h>

namespace AirbotSimulator::Simulation {

struct SystemPipeline_t {
    void update(World_t& world, float dt);
};

}  // namespace AirbotSimulator::Simulation
