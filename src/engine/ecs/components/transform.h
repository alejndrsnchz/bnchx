#pragma once
#include "../../core/componentTraits.h"

struct Transform_t {
    float x, y;
};

template <>
struct ComponentTraits<Transform_t>
    : ComponentTraitsBase<ComponentID::Transform> {
    static constexpr std::string_view name = "Transform";
};
