#include <simulation/commands/commandManager.h>

namespace bnchx::Simulation {

void CommandManager_t::execute(World_t& world, std::unique_ptr<ICommand> cmd) {
        cmd->execute(world);
        history.push_back(std::move(cmd));
}

}  // namespace bnchx::Simulation
