#include <simulation/simulation.h>
#include <engine/render/render.h>
#include <engine/resources/resourceManager.h>

#if SIMENGINE_WITH_EDITOR
#include <editor/editor.h>
#include <editor/layout.h>
#endif

#include <raylib.h>
#include <filesystem>
#if SIMENGINE_WITH_EDITOR
#include <optional>
#endif

int main() {
    namespace Render = AirbotSimulator::Render;
    namespace Simulation = AirbotSimulator::Simulation;
#if SIMENGINE_WITH_EDITOR
    namespace Editor = AirbotSimulator::Editor;
#endif

    SetConfigFlags(FLAG_WINDOW_MAXIMIZED);
    InitWindow(0, 0, "Simulation");
    SetTargetFPS(60);

    Render::ResourceManager_t resources;
    Render::RenderSystem_t renderer(resources);

    const std::filesystem::path assetDirectory =
        std::filesystem::path(GetApplicationDirectory()) / "assets";
    resources.init({
        (assetDirectory / "bot.png").string(),
        (assetDirectory / "heat.png").string()
    });

    Simulation::Simulation_t simulation;
    simulation.init();

#if SIMENGINE_WITH_EDITOR
    std::optional<Editor::Editor_t> editor{std::in_place};
#endif

    while (!WindowShouldClose()) {
        const float dt = GetFrameTime();
        Rectangle viewport = {
            0.0f,
            0.0f,
            static_cast<float>(GetScreenWidth()),
            static_cast<float>(GetScreenHeight())
        };

#if SIMENGINE_WITH_EDITOR
        const Editor::Layout_t layout = Editor::Layout_t::compute();
        viewport = layout.viewport;
#endif

        simulation.update(dt);

        BeginDrawing();
        ClearBackground({29, 32, 33, 255});
        renderer.draw(simulation.getWorld(), viewport);

#if SIMENGINE_WITH_EDITOR
        editor->update(simulation.getWorld(), layout);
#endif

        EndDrawing();
    }

    simulation.shutdown();
#if SIMENGINE_WITH_EDITOR
    editor.reset();
#endif
    resources.unload();
    CloseWindow();

    return 0;
}
