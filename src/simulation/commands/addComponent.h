#pragma once
#include "icommand.h"
#include <functional>

struct AddComponentCommand : ICommand {
    Entity_t entity;
    std::any component;
    std::function<void(World_t&, Entity_t, std::any&)> addFunc;

    void execute(World_t& world) override {
        addFunc(world, entity, component);
    }
};


