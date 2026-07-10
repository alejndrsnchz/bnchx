#pragma once
#include "../../../simulation/world.h"
#include "../../layout.h"

struct Hierarchy {
    void update(World_t &world, Layout_t layout);

private:
    Vector2 scroll{};
};
