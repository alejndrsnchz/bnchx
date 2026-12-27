#pragma once
#include <simulation/world.h>

namespace bnchx::Simulation {

struct SystemPipeline_t {
    void update(World_t& world, float dt);
};

}  // namespace bnchx::Simulation
