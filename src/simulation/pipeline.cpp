#include <simulation/pipeline.h>
#include <engine/ecs/systems/movementSystem.h>
#include <engine/ecs/systems/sensorsSystem.h>
#include <engine/ecs/systems/heatSourceSystem.h>

namespace AirbotSimulator::Simulation {


void SystemPipeline_t::update(World_t& world, float dt) {
    ECS::movementSystem(world, dt);
    ECS::sensorsSystem(world, dt);
    ECS::heatSourceSystem(world, dt);
}

}  // namespace AirbotSimulator::Simulation
