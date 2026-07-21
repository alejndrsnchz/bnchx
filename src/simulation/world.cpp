#include <simulation/world.h>
#include <engine/ecs/components/components.h>
#include <engine/ecs/components/componentCatalog.h>

#include <cassert>

namespace AirbotSimulator::Simulation {

ECS::Entity_t World_t::createEntity() {
    ECS::Entity_t entity = ecs.createEntity();
    return entity;
}

ECS::Entity_t World_t::createBot(Core::Vect2_t position) {
    ECS::Entity_t entity = ecs.createEntity();
    ECS::Transform_t transform{position.x, position.y};
    ECS::Velocity_t velocity{0.f, 0.f};
    ECS::Sprite_t sprite{0, 5.f, 0, 0, 0};
    ECS::Sensor_t<ECS::Temperature_t> sensor{true, 0.f};
    ecs.addComponent(entity, transform);
    ecs.addComponent(entity, velocity);
    ecs.addComponent(entity, sprite);
    ecs.addComponent(entity, sensor);
    return entity;
}

ECS::ComponentMask World_t::getMask(ECS::Entity_t entity) {
    return ecs.getMask(entity);
}

const ECS::ComponentInfo& World_t::getComponentInfo(ECS::ComponentID id) const {
    const auto index = static_cast<std::size_t>(id);
    assert(index < ECS::componentCatalog.size() && "Invalid component ID");
    return ECS::componentCatalog[index];
}

ECS::Entity_t World_t::createHeatSource(Core::Vect2_t position) {
    ECS::Entity_t entity = ecs.createEntity();
    ECS::Transform_t transform{position.x, position.y};
    ECS::HeatSource_t heatSource{true, 600.f, 400.f, 4.f};
    ECS::Sprite_t sprite{1, 2.0f, 0, 0, 0};
    ecs.addComponent(entity, transform);
    ecs.addComponent(entity, heatSource);
    ecs.addComponent(entity, sprite);
    return entity;
}

}  // namespace AirbotSimulator::Simulation
