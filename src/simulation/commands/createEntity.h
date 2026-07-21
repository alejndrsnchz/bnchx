#pragma once
#include <simulation/commands/icommand.h>

namespace AirbotSimulator::Simulation {

struct CreateEntityCommand : ICommand {
    inline void execute(World_t& world) override{
        world.createBot(position);
    }
    inline void undo(World_t& world) override{
        // No need to implement undo for entity creation in this simple example
    }
    Core::Vect2_t position;
};

}  // namespace AirbotSimulator::Simulation
