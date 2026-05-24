#pragma once
#include "../core/registry.h"
#include <cstddef>
#include <raylib.h>

class RenderSystem_t {

public:
  RenderSystem_t(size_t wnWd, size_t wnHgt, char wnNm[64]);

  void update(Registry_t &registry);
  ~RenderSystem_t();

private:
  size_t screenWidht, screenHeight;
};
