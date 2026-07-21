#pragma once
#include <simulation/world.h>

namespace AirbotSimulator::Simulation {

struct ICommand {
    virtual inline void execute(World_t& world) = 0;
    virtual void undo(World_t& world) = 0;
    virtual ~ICommand() = default;
};

}  // namespace AirbotSimulator::Simulation
