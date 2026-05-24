#include "../engine/core/registry.h"
#include "../engine/ecs/components/transform.h"
#include "../engine/ecs/components/velocity.h"
#include "../engine/ecs/entity.h"
#include "../engine/ecs/systems/movementSystem.h"
#include "../editor/editor.h"
#include "../render/render.h"

int main(void) {
  Registry_t registry{};
  Editor_t editor;
  Entity_t ent = 1;
  addComponent<Transform_t>(registry, ent, {40.f, 40.f});
  addComponent<Velocity_t>(registry, ent, {5.f, 15.f});
  Entity_t ent2 = 2;

  addComponent<Velocity_t>(registry, ent2, {9.f, 2.f});
  addComponent<Transform_t>(registry, ent2, {90.f, 78.f});
  RenderSystem_t render{900, 500, (char *)"Simulator"};
  while (!WindowShouldClose()) {
    float dt = GetFrameTime();
    movementSystem(registry, dt);
    ClearBackground(BLACK);
    editor.update(registry);
    render.update(registry);
  }
  return 0;
}
