#pragma once
#include <cstddef>
#include <string_view>

namespace AirbotSimulator::ECS {

enum class ComponentID : std::size_t {
    Transform,
    Velocity,
    Sprite,
    HeatSource,
    TemperatureSensor,
    HumiditySensor,
    PressureSensor,
    CO2Sensor,
    COSensor,
    Count
};

struct ComponentInfo {
    ComponentID id;
    std::string_view name;
    bool editable;
};

template <typename T>
struct ComponentTraits;

template <ComponentID ID>
struct ComponentTraitsBase {
    static constexpr ComponentID id = ID;
    static constexpr bool editable = true;
};

}  // namespace AirbotSimulator::ECS
