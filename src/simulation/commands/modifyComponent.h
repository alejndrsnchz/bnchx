#pragma once
#include <simulation/commands/icommand.h>
#include <functional>
#include <any>

namespace AirbotSimulator::Simulation {


struct ModifyComponentCommand : ICommand {
    ECS::Entity_t entity;
    std::any oldValue;
    std::any newValue;
    std::function<void(World_t&, ECS::Entity_t, std::any&)> modifyFunc;
    void execute(World_t& world) override {
        modifyFunc(world, entity, newValue);
    }
    void undo(World_t& world) override {
        modifyFunc(world, entity, oldValue);
    }
};

}  // namespace AirbotSimulator::Simulation
