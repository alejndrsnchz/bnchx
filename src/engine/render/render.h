#pragma once
#include <simulation/world.h>
#include <raylib.h>

namespace AirbotSimulator::Render {

struct ResourceManager_t;

class RenderSystem_t {
public:
    explicit RenderSystem_t(ResourceManager_t& resources);
    void draw(Simulation::World_t& world, Rectangle viewport);

private:
    ResourceManager_t& resources;
};

}  // namespace AirbotSimulator::Render
