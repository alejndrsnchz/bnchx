#pragma once
#include <engine/core/componentTraits.h>

namespace AirbotSimulator::ECS {

struct Velocity_t {
    float vx, vy;
};

template <>
struct ComponentTraits<Velocity_t>
    : ComponentTraitsBase<ComponentID::Velocity> {
    static constexpr std::string_view name = "Velocity";
};

}  // namespace AirbotSimulator::ECS
