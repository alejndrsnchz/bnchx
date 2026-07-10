#include "../../../simulation/world.h"
#include "../components/sensor.h"
#include "../components/heatSource.h"
#include "../components/transform.h"
#include <math.h>

void heatSourceSystem(World_t& world, float dt) {
    world.each<Sensor_t<Temperature_t>>([&](Entity_t e, Sensor_t<Temperature_t>& sensor) {
        auto& transform = world.getComponent<Transform_t>(e);
        float totalHeat = world.getSettings().temperature; // base del mundo
        
        world.each<HeatSource_t>([&](Entity_t src, HeatSource_t& heat) {
            auto& srcTransform = world.getComponent<Transform_t>(src);
            float dx = transform.x - srcTransform.x;
            float dy = transform.y - srcTransform.y;
            float dist = sqrtf(dx*dx + dy*dy);
            
            if (dist < heat.radius) {
                float influence = heat.intensity * (1.f - dist / heat.radius);
                totalHeat += influence;
            }
        });
        
        sensor.data = totalHeat;
    });
}
