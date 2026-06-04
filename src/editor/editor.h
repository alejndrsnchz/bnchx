#pragma once
#include "../simulation/world.h"
#include "../simulation/commands/commandManager.h"
#include "render.h"

struct Editor_t {
    Entity_t selected = 0;
    template <typename T> T *getComp(World_t &world) {
        if (selected != 0 && world.hasComponent<T>( selected)) {

        return &world.getComponent<T>(selected);
        }
        return nullptr;
    }
    void update(World_t &world, Layout_t layout);
    void handleInput(World_t &world);
    void render(World_t &world, Layout_t layout);
    void getSelected(World_t &world);
private:
    CommandManager_t commandManager;
};
