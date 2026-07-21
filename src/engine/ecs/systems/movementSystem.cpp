#include <engine/ecs/systems/movementSystem.h>
#include <engine/ecs/components/transform.h>
#include <engine/ecs/components/velocity.h>

namespace AirbotSimulator::ECS {

void movementSystem(Simulation::World_t& world, float dt) {

  world.each<Transform_t>([&](Entity_t entity, Transform_t &transform) {
    if (!world.hasComponent<Velocity_t>(entity))
      return;
    auto &vel = world.getComponent<Velocity_t>(entity);

    transform.x += vel.vx * dt;
    transform.y += vel.vy * dt;
  });
}

}  // namespace AirbotSimulator::ECS
