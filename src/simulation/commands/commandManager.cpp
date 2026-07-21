#include <simulation/commands/commandManager.h>

namespace AirbotSimulator::Simulation {

void CommandManager_t::execute(World_t& world, std::unique_ptr<ICommand> cmd) {
        cmd->execute(world);
        history.push_back(std::move(cmd));
}

}  // namespace AirbotSimulator::Simulation
