#include "pipeline.h"
#include "../engine/ecs/systems/movementSystem.h"

void SystemPipeline_t::update(World_t& world, float dt) {
    movementSystem(world, dt);
 }
