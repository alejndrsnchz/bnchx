#pragma once
#include "../../../simulation/world.h"
#include "../../layout.h"

struct Log{
    void update(World_t &world, Layout_t layout, Entity_t selected);

private:
    Vector2 scroll{};
};
