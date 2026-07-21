#pragma once
#include <vector>
#include <memory>
#include <simulation/world.h>
#include <simulation/commands/icommand.h>

namespace AirbotSimulator::Simulation {

struct CommandManager_t {
    void execute(World_t& world, std::unique_ptr<ICommand> cmd);
private:
    std::vector<std::unique_ptr<ICommand>> history;
};

}  // namespace AirbotSimulator::Simulation
