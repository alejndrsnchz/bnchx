#pragma once
#include "../resources/resourceManager.h"
#include "../../simulation/world.h"
#include <cstddef>
#include <raylib.h>

class RenderSystem_t {

public:
    RenderSystem_t() = default;
    RenderSystem_t(size_t wnWd, size_t wnHgt, char wnNm[64]);
    void update(World_t &world, ResourceManager_t &resource, Rectangle viewport);
    void close();
private:
  size_t screenWidht, screenHeight;
};

struct Layout_t {
    Rectangle hierarchy;
    Rectangle viewport;
    Rectangle inspector;
    
    static Layout_t compute();
};
