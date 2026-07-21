#include <simulation/world.h>
#include <engine/ecs/components/sensor.h>
#include <engine/ecs/components/heatSource.h>
#include <engine/ecs/components/transform.h>
#include <algorithm>
#include <cmath>

namespace AirbotSimulator::ECS {

void heatSourceSystem(Simulation::World_t& world, float /*dt*/) {
    world.each<Sensor_t<Temperature_t>>([&](Entity_t e, Sensor_t<Temperature_t>& sensor) {
        if (!sensor.active || !world.hasComponent<Transform_t>(e)) return;

        auto& transform = world.getComponent<Transform_t>(e);
        const float ambientTemperature = world.getSettings().temperature;
        float measuredTemperature = ambientTemperature;
        
        world.each<HeatSource_t>([&](Entity_t src, HeatSource_t& source) {
            if (!source.active || source.influenceRadius <= 0.0f ||
                !world.hasComponent<Transform_t>(src)) {
                return;
            }

            auto& srcTransform = world.getComponent<Transform_t>(src);
            float dx = transform.x - srcTransform.x;
            float dy = transform.y - srcTransform.y;
            const float distance = std::sqrt(dx*dx + dy*dy);
            if (distance >= source.influenceRadius) return;

            const float normalizedDistance = std::clamp(
                distance / source.influenceRadius, 0.0f, 1.0f
            );
            const float attenuation = std::pow(
                1.0f - normalizedDistance,
                std::max(source.falloffExponent, 0.0f)
            );
            const float temperatureExcess = std::max(
                source.temperatureCelsius - ambientTemperature, 0.0f
            );
            measuredTemperature += temperatureExcess * attenuation;
        });
        
        sensor.data = measuredTemperature;
    });
}

}  // namespace AirbotSimulator::ECS
