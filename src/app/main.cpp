#include "../simulation/simulation.h"

#if SIMENGINE_WITH_EDITOR
#include "../editor/editor.h"
#include "../editor/layout.h"
#endif

#include <raylib.h>

int main() {
    Simulation_t simulation;
    simulation.init();

#if SIMENGINE_WITH_EDITOR
    Editor_t editor;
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
        const Layout_t layout = Layout_t::compute();
        viewport = layout.viewport;
#endif

        simulation.update(dt);

        BeginDrawing();
        ClearBackground({29, 32, 33, 255});
        simulation.draw(viewport);

#if SIMENGINE_WITH_EDITOR
        editor.update(simulation.getWorld(), layout);
#endif

        EndDrawing();
    }

    return 0;
}
