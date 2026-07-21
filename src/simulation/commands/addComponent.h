#pragma once
#include <simulation/commands/icommand.h>
#include <functional>
#include <any>

namespace AirbotSimulator::Simulation {

struct AddComponentCommand : ICommand {
    ECS::Entity_t entity;
    std::any component;
    std::function<void(World_t&, ECS::Entity_t, std::any&)> addFunc;

    void execute(World_t& world) override {
        addFunc(world, entity, component);
    }
};

}  // namespace AirbotSimulator::Simulation
