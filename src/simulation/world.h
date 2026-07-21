#pragma once
#include <engine/core/registry.h>
#include <engine/core/mathTypes.h>

namespace AirbotSimulator::Simulation {

struct WorldSettings_t {
    float gravity    = -9.8f;
    float airDensity = 1.2f;
    float windStrength = 0.f;
    float temperature = 20.f;
    float timeStep = 0.016f; // ~60 FPS
    float oxygenLevel = 21.f;
    float pressure = 101.3f;
    float humidity = 50.f;
    float CO2Level = 0.04f;
    float COLevel = 0.01f;
    float GasDiffusionRate = 0.1f;
    Core::Vect2_t windDirection = {0, 0};
    Core::Bound_t bounds = {0, 0, 900, 500};
};

struct World_t {
    ECS::Entity_t createEntity();
    ECS::Entity_t createBot(Core::Vect2_t position);
    ECS::Entity_t createHeatSource(Core::Vect2_t position);
    template <typename T>
    void addComponent(ECS::Entity_t entity, const T &component) {
        ecs.addComponent(entity, component);
    }
    template <typename T>
    T &getComponent(ECS::Entity_t entity) {
        return ecs.getComponent<T>(entity);
    }
    template <typename T>
    bool hasComponent(ECS::Entity_t entity) {
        return ecs.hasComponent<T>(entity);
    }

    ECS::ComponentMask getMask(ECS::Entity_t entity);
    const ECS::ComponentInfo& getComponentInfo(ECS::ComponentID id) const;

    template <typename T, typename Func>
    void each(Func func) {
        ecs.each<T>(func);
    }

    const WorldSettings_t getSettings() { return settings; }

private:
    ECS::Registry_t ecs;
    WorldSettings_t settings;
};

}  // namespace AirbotSimulator::Simulation
