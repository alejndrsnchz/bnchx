#include <engine/ecs/systems/sensorsSystem.h>
#include <simulation/world.h>

namespace AirbotSimulator::ECS {

template <typename T>
void updateSensor(Simulation::World_t& world) {
    world.each<Sensor_t<T>>([&](Entity_t, Sensor_t<T>& sensor) {
        if (!sensor.active) return;
        sensor.data = getWorldValue<T>(world.getSettings());
    });
}

void sensorsSystem(Simulation::World_t& world, float /*dt*/) {
    updateSensor<Temperature_t>(world);
    updateSensor<CO2_t>(world);
    updateSensor<CO_t>(world);
    updateSensor<Humidity_t>(world);
    updateSensor<Pressure_t>(world);
}

}  // namespace AirbotSimulator::ECS
