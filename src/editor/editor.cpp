#include "editor.h"
#include "../core/registry.h"
#include <raylib.h>

bool IsPointInCircle(float px, float py, Transform_t &t, float radius) {
  float dx = px - t.x;
  float dy = py - t.y;
  return (dx * dx + dy * dy) <= radius * radius;
}

void Editor_t::update(Registry_t &registry) {
  if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {

    Vector2 mouse = GetMousePosition();

    each<Transform_t>(registry, [&](Entity_t e, Transform_t &t) {
      if (IsPointInCircle(mouse.x, mouse.y, t, 20)) {
        selected = e;
      }
    });
    if (selected != 0 && hasComponent<Transform_t>(registry, selected)) {

      auto &t = getComponent<Transform_t>(registry, selected);
      auto &v = getComponent<Velocity_t>(registry, selected);

      DrawText("Inspector", 10, 10, 20, WHITE);

      DrawText(TextFormat("x: %f", t.x), 10, 40, 20, WHITE);
      DrawText(TextFormat("y: %f", t.y), 10, 70, 20, WHITE);
    }
  }
}
