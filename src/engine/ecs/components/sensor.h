#pragma once
#include <engine/core/componentTraits.h>

namespace AirbotSimulator::ECS {

struct Temperature_t { float value; };
struct Humidity_t    { float value; };
struct Pressure_t    { float value; };
struct CO2_t         { float value; };
struct CO_t          { float value; };

template <typename T>
struct Sensor_t {
    bool active = true;
    float data;
};

template <>
struct ComponentTraits<Sensor_t<Temperature_t>>
    : ComponentTraitsBase<ComponentID::TemperatureSensor> {
    static constexpr std::string_view name = "Temperature Sensor";
    static constexpr bool editable = false;
};

template <>
struct ComponentTraits<Sensor_t<Humidity_t>>
    : ComponentTraitsBase<ComponentID::HumiditySensor> {
    static constexpr std::string_view name = "Humidity Sensor";
    static constexpr bool editable = false;
};

template <>
struct ComponentTraits<Sensor_t<Pressure_t>>
    : ComponentTraitsBase<ComponentID::PressureSensor> {
    static constexpr std::string_view name = "Pressure Sensor";
    static constexpr bool editable = false;
};

template <>
struct ComponentTraits<Sensor_t<CO2_t>>
    : ComponentTraitsBase<ComponentID::CO2Sensor> {
    static constexpr std::string_view name = "CO2 Sensor";
    static constexpr bool editable = false;
};

template <>
struct ComponentTraits<Sensor_t<CO_t>>
    : ComponentTraitsBase<ComponentID::COSensor> {
    static constexpr std::string_view name = "CO Sensor";
    static constexpr bool editable = false;
};

}  // namespace AirbotSimulator::ECS
