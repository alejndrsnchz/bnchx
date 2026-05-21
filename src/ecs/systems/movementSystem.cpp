#include "movementSystem.h"
#include <iostream>

void movementSystem(Registry_t &registry, float dt) {

  each<Transform_t>(registry, [&](Entity_t entity, Transform_t &transform) {
    if (!hasComponent<Velocity_t>(registry, entity))
      return;
    auto &vel = getComponent<Velocity_t>(registry, entity);

    transform.x += vel.vx * dt;
    transform.y += vel.vx * dt;
    std::cout << "MOVE: " << transform.x << std::endl;
  });
}
