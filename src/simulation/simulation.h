#pragma once
#include "world.h"
#include "pipeline.h"
#include <memory>

struct ResourceManager_t;
class RenderSystem_t;

struct Simulation_t {
    Simulation_t();
    ~Simulation_t();

    void init();
    void update(float dt);
    void draw(Rectangle viewport);
    void shutdown();
    World_t& getWorld();

private:
    World_t world;
    std::unique_ptr<ResourceManager_t> resources;
    std::unique_ptr<RenderSystem_t> render;
    SystemPipeline_t systems;
};
