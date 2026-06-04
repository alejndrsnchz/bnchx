#pragma once
#include "icommand.h"
#include "../ecs/components/transform.h"
#include "../ecs/components/velocity.h"
#include "../ecs/components/sprite.h"

struct CreateEntityCommand : ICommand {
    inline void execute(World_t& world) override{
        Transform_t transform{position.x, position.y};
        Velocity_t velocity{0.f, 0.f};
        Sprite_t sprite{0, 5.f, 0, 0, 0};
        Entity_t entity = world.createEntity();
        world.addComponent(entity, transform);
        world.addComponent(entity, velocity);
        world.addComponent(entity, sprite);
    }
    inline void undo(World_t& world) override{
        // No need to implement undo for entity creation in this simple example
    }
    Vector2 position;
};
