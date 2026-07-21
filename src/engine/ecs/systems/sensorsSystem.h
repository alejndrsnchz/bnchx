#pragma once
#include <simulation/world.h>
#include <engine/ecs/components/sensor.h>

namespace AirbotSimulator::ECS {



void sensorsSystem(Simulation::World_t& world, float dt);

template <typename T>
float getWorldValue(const Simulation::WorldSettings_t& settings);

template <> inline float getWorldValue<Temperature_t>(const Simulation::WorldSettings_t& s) { return s.temperature; }
template <> inline float getWorldValue<CO2_t>(const Simulation::WorldSettings_t& s)         { return s.CO2Level; }
template <> inline float getWorldValue<CO_t>(const Simulation::WorldSettings_t& s)          { return s.COLevel; }
template <> inline float getWorldValue<Humidity_t>(const Simulation::WorldSettings_t& s)    { return s.humidity; }
template <> inline float getWorldValue<Pressure_t>(const Simulation::WorldSettings_t& s)    { return s.pressure; }

}  // namespace AirbotSimulator::ECS
