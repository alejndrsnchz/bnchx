#pragma once
#include "../../core/componentTraits.h"

struct HeatSource_t {
    bool isActive; // Whether the heat source is currently active
    float heat; // The amount of heat emitted by the source
    float radius; // The radius of effect for the heat source
    float intensity; // The intensity of the heat source, affecting how quickly it heats up nearby entities
};

template <>
struct ComponentTraits<HeatSource_t>
    : ComponentTraitsBase<ComponentID::HeatSource> {
    static constexpr std::string_view name = "Heat Source";
};
