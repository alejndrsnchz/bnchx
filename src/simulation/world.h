#pragma once
#include "../engine/core/registry.h"
#include <raylib.h>


struct WorldSettings_t {
    float gravity    = -9.8f;
    float airDensity = 1.2f;
    Rectangle bounds = {0, 0, 900, 500};
};

struct World_t {
    Entity_t createEntity();
    template <typename T>
    void addComponent(Entity_t entity, const T &component) {
        ecs.addComponent(entity, component);
    }
     template <typename T> T &getComponent(Entity_t entity) {
        return ecs.getComponent<T>(entity);
    }
     template <typename T> bool hasComponent(Entity_t entity) {
        return ecs.hasComponent<T>(entity);
    }

    template <typename T, typename Func>
    void each(Func func) {
        ecs.each<T>(func);
    }

private:
    Registry_t ecs;
    WorldSettings_t settings;
};
