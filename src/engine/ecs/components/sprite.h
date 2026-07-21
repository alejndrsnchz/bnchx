#pragma once
#include <engine/core/componentTraits.h>
#include <cstdint>

namespace AirbotSimulator::ECS {

struct Sprite_t {
    uint32_t textureID;
    float scale;
    int frameCount;
    float frameTime;
    bool loop;
};

template <>
struct ComponentTraits<Sprite_t>
    : ComponentTraitsBase<ComponentID::Sprite> {
    static constexpr std::string_view name = "Sprite";
};

}  // namespace AirbotSimulator::ECS
