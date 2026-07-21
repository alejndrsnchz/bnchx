#pragma once
#include <engine/core/componentTraits.h>

namespace AirbotSimulator::ECS {

struct HeatSource_t {
    bool active = true;
    float temperatureCelsius = 600.0f;
    float influenceRadius = 400.0f;
    float falloffExponent = 4.0f;
};

template <>
struct ComponentTraits<HeatSource_t>
    : ComponentTraitsBase<ComponentID::HeatSource> {
    static constexpr std::string_view name = "Heat Source";
};

}  // namespace AirbotSimulator::ECS
