#include "pipeline.h"
#include "../engine/ecs/systems/movementSystem.h"
#include "../engine/ecs/systems/sensorsSystem.h"
#include "../engine/ecs/systems/heatSourceSystem.h"


void SystemPipeline_t::update(World_t& world, float dt) {
    movementSystem(world, dt);
    sensorsSystem(world, dt);
    heatSourceSystem(world, dt);
}
