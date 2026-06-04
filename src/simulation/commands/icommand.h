#pragma once
#include "../world.h"

struct ICommand {
    virtual inline void execute(World_t& world) = 0;
    virtual void undo(World_t& world) = 0;
    virtual ~ICommand() = default;
};
