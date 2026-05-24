#pragma once
#include "../engine/core/registry.h"

struct Editor_t {

  Entity_t selected = 0;
  template <typename T> T *getTransform(Registry_t &registry) {
    if (selected != 0 && hasComponent<T>(registry, selected)) {

      return &getComponent<T>(registry, selected);
    }
    return nullptr;
  }
  void update(Registry_t &registry);
  void render(Registry_t &registry);
  void getSelected(Registry_t &registry);
};
