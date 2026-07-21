#include <simulation/simulation.h>

namespace AirbotSimulator::Simulation {

void Simulation_t::init() {
    world = World_t{};
    world.createHeatSource({400.0f, 250.0f});
    systems = SystemPipeline_t{};
}   

void Simulation_t::update(float dt) {
    systems.update(world, dt);
}

World_t& Simulation_t::getWorld() {
    return world;
}

void Simulation_t::shutdown() {
}

}  // namespace AirbotSimulator::Simulation
