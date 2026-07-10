#include "simulation.h"
#include <filesystem>
#include <memory>
#include <raylib.h>
#include "../engine/ecs/components/transform.h"
#include "../engine/ecs/components/sprite.h"
#include "../engine/ecs/components/heatSource.h"
#include "../engine/resources/resourceManager.h"
#include "../engine/render/render.h"

Simulation_t::Simulation_t() = default;

void Simulation_t::init() {
    world = World_t{};
    resources = std::make_unique<ResourceManager_t>();
    render = std::make_unique<RenderSystem_t>(900, 500, (char*)"Simulation");

    const std::filesystem::path assetDirectory =
        std::filesystem::path(GetApplicationDirectory()) / "assets";
    resources->init({
        (assetDirectory / "bot.png").string(),
        (assetDirectory / "heat.png").string()
    });

    Entity_t e = world.createEntity();
    HeatSource_t heatSource = {true, 600.f, 400.f, 4.f};
    Transform_t transform = {400.0f, 250.0f};
    Sprite_t sprite = {1, 2.0f, 0, 0, 0};
    world.addComponent<Transform_t>(e, transform);
    world.addComponent<HeatSource_t>(e, heatSource);
    world.addComponent<Sprite_t>(e, sprite);
    systems = SystemPipeline_t{};
}   

void Simulation_t::update(float dt) {
    systems.update(world, dt);
}

void Simulation_t::draw(Rectangle viewport) {
    render->draw(world, *resources, viewport);
}

World_t& Simulation_t::getWorld() {
    return world;
}

void Simulation_t::shutdown() {
    resources->unload();
    render->close();
    render.reset();
    resources.reset();
}


Simulation_t::~Simulation_t() {
    shutdown();
}
