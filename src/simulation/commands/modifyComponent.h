#pragma once
#include "icommand.h"
#include <functional>
#include <any>


struct ModifyComponentCommand : ICommand {
    Entity_t entity;
    std::any oldValue;
    std::any newValue;
    std::function<void(World_t&, Entity_t, std::any&)> modifyFunc;
    void execute(World_t& world) override {
        modifyFunc(world, entity, newValue);
    }
    void undo(World_t& world) override {
        modifyFunc(world, entity, oldValue);
    }
};
