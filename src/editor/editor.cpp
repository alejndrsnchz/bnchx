#include "editor.h"
#include "../core/registry.h"
#include "raygui.h"
#include "UI/GUI.h"
#include <iostream>

bool IsPointInCircle(float px, float py, Transform_t &t, float radius) {
  float dx = px - t.x;
  float dy = py - t.y;
  return (dx * dx + dy * dy) <= radius * radius;
}

void Editor_t::getSelected(Registry_t &registry) {
  if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {

    Vector2 mouse = GetMousePosition();

    each<Transform_t>(registry, [&](Entity_t e, Transform_t &t) {
      if (IsPointInCircle(mouse.x, mouse.y, t, 20)) {
        std::cout << "Selected" << e << "\n";
        selected = e;
      }
    });
  }
}

void Editor_t::update(Registry_t &registry) {
  getSelected(registry);
  render(registry);
}

void Editor_t::render(Registry_t &registry) {
  GuiPanel(Rectangle{725, 20, 150, 80}, "Velocity (transform)");
  auto v = getTransform<Velocity_t>(registry);
  if (selected == 0 || !v) {
    GuiLabel(Rectangle{730, 30, 100, 50}, "No entity selected");
    return;
  }
    guiFormatLabel(Rectangle{728, 5, 50, 90}, "Ent->%d", selected);
    guiFloatSlider(Rectangle{776, 60, 80, 15}, "X->%.2f", &v->vx, -10, 30);
    guiFloatSlider(Rectangle{776, 80, 80, 15}, "Y->%.2f", &v->vy, -10, 30);
}
