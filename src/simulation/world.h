#pragma once
#include "../engine/core/registry.h"
#include <raylib.h>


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
    Vector2 windDirection = {0, 0};
    Rectangle bounds = {0, 0, 900, 500};
};

struct World_t {
    Entity_t createEntity();
    Entity_t createBot(Vector2 position);
    Entity_t createHeatSource(Vector2 position);
    template <typename T>
    void addComponent(Entity_t entity, const T &component) {
        ecs.addComponent(entity, component);
    }
    template <typename T>
    T &getComponent(Entity_t entity) {
        return ecs.getComponent<T>(entity);
    }
    template <typename T>
    bool hasComponent(Entity_t entity) {
        return ecs.hasComponent<T>(entity);
    }

    ComponentMask getMask(Entity_t entity);
    const ComponentInfo& getComponentInfo(ComponentID id) const;

    template <typename T, typename Func>
    void each(Func func) {
        ecs.each<T>(func);
    }

    const WorldSettings_t getSettings() { return settings; }

private:
    Registry_t ecs;
    WorldSettings_t settings;
};
