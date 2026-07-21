#pragma once
#include <simulation/world.h>
#include <simulation/pipeline.h>

namespace AirbotSimulator::Simulation {

struct Simulation_t {
    void init();
    void update(float dt);
    void shutdown();
    World_t& getWorld();

private:
    World_t world;
    SystemPipeline_t systems;
};

}  // namespace AirbotSimulator::Simulation
