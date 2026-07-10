#include "sensorsSystem.h"
#include "../../../simulation/world.h"

template <typename T>
void updateSensor(World_t& world) {
    world.each<Sensor_t<T>>([&](Entity_t e, Sensor_t<T>& sensor) {
        sensor.data = getWorldValue<T>(world.getSettings());
    });
}

void sensorsSystem(World_t& world, float dt) {
    updateSensor<Temperature_t>(world);
    updateSensor<CO2_t>(world);
    updateSensor<CO_t>(world);
    updateSensor<Humidity_t>(world);
    updateSensor<Pressure_t>(world);
}
