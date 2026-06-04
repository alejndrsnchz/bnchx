#include "movementSystem.h"
#include "../ecs/components/transform.h"
#include "../ecs/components/velocity.h"

void movementSystem(World_t &world, float dt) {

  world.each<Transform_t>([&](Entity_t entity, Transform_t &transform) {
    if (!world.hasComponent<Velocity_t>(entity))
      return;
    auto &vel = world.getComponent<Velocity_t>(entity);

    transform.x += vel.vx * dt;
    transform.y += vel.vy * dt;
  });
}
