#include "world.h"
#include "../engine/ecs/components/components.h"
#include "../engine/ecs/components/componentCatalog.h"

#include <cassert>
#include <raylib.h>

Entity_t World_t::createEntity() {
    Entity_t entity = ecs.createEntity();
    return entity;
}

Entity_t World_t::createBot(Vector2 position) {
    Entity_t entity = ecs.createEntity();
    Transform_t transform{position.x, position.y};
    Velocity_t velocity{0.f, 0.f};
    Sprite_t sprite{0, 5.f, 0, 0, 0};
    Sensor_t<Temperature_t> sensor{true, 0.f};
    ecs.addComponent(entity, transform);
    ecs.addComponent(entity, velocity);
    ecs.addComponent(entity, sprite);
    ecs.addComponent(entity, sensor);
    return entity;
}

ComponentMask World_t::getMask(Entity_t entity) {
    return ecs.getMask(entity);
}

const ComponentInfo& World_t::getComponentInfo(ComponentID id) const {
    const auto index = static_cast<std::size_t>(id);
    assert(index < componentCatalog.size() && "Invalid component ID");
    return componentCatalog[index];
}

Entity_t World_t::createHeatSource(Vector2 position) {
    Entity_t entity = ecs.createEntity();
    Transform_t transform{position.x, position.y};
    HeatSource_t heatSource{true, 600.f, 400.f, 4.f};
    Sprite_t sprite{1, 2.0f, 0, 0, 0};
    ecs.addComponent(entity, transform);
    ecs.addComponent(entity, heatSource);
    ecs.addComponent(entity, sprite);
    return entity;
}
