#pragma once
#include <engine/ecs/components/components.h>

#include <array>
#include <cstddef>

namespace AirbotSimulator::ECS {

template <typename T>
consteval ComponentInfo makeComponentInfo() {
    return {
        ComponentTraits<T>::id,
        ComponentTraits<T>::name,
        ComponentTraits<T>::editable
    };
}

inline constexpr std::size_t COMPONENT_COUNT =
    static_cast<std::size_t>(ComponentID::Count);

inline constexpr std::array<ComponentInfo, COMPONENT_COUNT> componentCatalog = {{
    makeComponentInfo<Transform_t>(),
    makeComponentInfo<Velocity_t>(),
    makeComponentInfo<Sprite_t>(),
    makeComponentInfo<HeatSource_t>(),
    makeComponentInfo<Sensor_t<Temperature_t>>(),
    makeComponentInfo<Sensor_t<Humidity_t>>(),
    makeComponentInfo<Sensor_t<Pressure_t>>(),
    makeComponentInfo<Sensor_t<CO2_t>>(),
    makeComponentInfo<Sensor_t<CO_t>>()
}};

static_assert([] {
    for (std::size_t i = 0; i < componentCatalog.size(); ++i) {
        if (static_cast<std::size_t>(componentCatalog[i].id) != i) {
            return false;
        }
    }
    return true;
}(), "Component catalog must contain every ComponentID in enum order");

}  // namespace AirbotSimulator::ECS
