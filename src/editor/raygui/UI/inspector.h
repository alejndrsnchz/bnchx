#pragma once
#include "../../../simulation/world.h"
#include "../../layout.h"

#include <array>

struct Inspector {
    void update(World_t &world, Layout_t layout, Entity_t selected);

private:
    Entity_t inspectedEntity = 0;
    std::array<bool, static_cast<std::size_t>(ComponentID::Count)> componentOpen{};
    Vector2 summaryScroll{};
};
