#include "world.h"


Entity_t World_t::createEntity() {
    Entity_t entity = ecs.createEntity();
    return entity;
}
