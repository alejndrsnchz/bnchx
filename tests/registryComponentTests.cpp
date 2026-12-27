#include <engine/core/registry.h>
#include <engine/ecs/components/transform.h>

#include <cassert>
#include <cstddef>

int main() {
    using namespace AirbotSimulator::ECS;

    Registry_t registry;
    const Entity_t entity = registry.createEntity();
    registry.addComponent(entity, Transform_t{1.0f, 2.0f});
    registry.addComponent(entity, Transform_t{3.0f, 4.0f});

    std::size_t visits = 0;
    registry.each<Transform_t>([&](Entity_t visitedEntity, Transform_t& transform) {
        assert(visitedEntity == entity);
        assert(transform.x == 3.0f);
        assert(transform.y == 4.0f);
        ++visits;
    });
    assert(visits == 1);

    registry.destroyEntity(entity);
    visits = 0;
    registry.each<Transform_t>([&](Entity_t, Transform_t&) {
        ++visits;
    });
    assert(visits == 0);
}
