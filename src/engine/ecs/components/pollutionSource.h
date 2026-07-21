#pragma once
#include <engine/core/componentTraits.h>

namespace AirbotSimulator::ECS {


template <typename T>
struct PollutionSource_t{
    bool isActive;
    T type;
    float contaminationRate;
    float density;
    float contaminationRadius;

};

}  // namespace AirbotSimulator::ECS
