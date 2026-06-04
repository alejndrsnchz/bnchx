#pragma once
#include <vector>
#include <memory>
#include "../world.h"
#include "icommand.h"

struct CommandManager_t {
    void execute(World_t& world, std::unique_ptr<ICommand> cmd);
private:
    std::vector<std::unique_ptr<ICommand>> history;
};
