#pragma once
#include "../../../simulation/world.h"
#include "../../layout.h"

struct Viewport {
    void update(World_t &world, Layout_t layout);
};
