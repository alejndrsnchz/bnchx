#include "simulation.h"
#include <raylib.h>
#include <raygui.h>

void Simulation_t::init() {
    world = World_t{};
    resources = ResourceManager_t{};
    render = RenderSystem_t(900, 500, (char*)"Simulation");
    editor = Editor_t{};
    resources.init({"assets/bot.png"});
    systems = SystemPipeline_t{};
}   

void Simulation_t::run() {
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        auto layout = Layout_t::compute();
        editor.update(world, layout);
        systems.update(world, dt);
        render.update(world, resources, layout.viewport);
    }
}

void Simulation_t::shutdown() {
    resources.unload();
    render.close(); 
}

