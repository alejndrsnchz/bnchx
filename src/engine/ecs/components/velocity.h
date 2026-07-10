#pragma once
#include "../../core/componentTraits.h"

struct Velocity_t {
    float vx, vy;
};

template <>
struct ComponentTraits<Velocity_t>
    : ComponentTraitsBase<ComponentID::Velocity> {
    static constexpr std::string_view name = "Velocity";
};
