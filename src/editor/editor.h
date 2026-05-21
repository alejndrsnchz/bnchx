#pragma once
#include "../core/registry.h"

struct Editor_t {

  Entity_t selected = 0;

  void update(Registry_t &registry);
  void render(Registry_t &registry);
};
