#pragma once
#include <engine/core/componentTraits.h>

namespace AirbotSimulator::ECS {

struct Transform_t {
    float x, y;
};

template <>
struct ComponentTraits<Transform_t>
    : ComponentTraitsBase<ComponentID::Transform> {
    static constexpr std::string_view name = "Transform";
};

}  // namespace AirbotSimulator::ECS
