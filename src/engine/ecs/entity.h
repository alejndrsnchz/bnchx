#pragma once
#include <cstdint>

namespace AirbotSimulator::ECS {

using Entity_t = uint32_t;

constexpr uint32_t ENTITY_INDEX_BITS = 20;
constexpr uint32_t ENTITY_GENERATION_BITS = 12;

constexpr uint32_t ENTITY_INDEX_MASK = (1u << ENTITY_INDEX_BITS) - 1;

inline uint32_t entityIndex(Entity_t e) {
    return e & ENTITY_INDEX_MASK;
}

inline uint32_t entityGeneration(Entity_t e) {
    return e >> ENTITY_INDEX_BITS;
}

inline Entity_t makeEntity(uint32_t index, uint32_t generation) {
    return (generation << ENTITY_INDEX_BITS) | index;
}

}  // namespace AirbotSimulator::ECS
