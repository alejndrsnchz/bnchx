#include <editor/raygui/UI/GUI.h>
#include <editor/raygui/UI/viewport.h>
#include <editor/raygui/UI/uiStyle.h>

namespace AirbotSimulator::Editor {

void Viewport::update(Simulation::World_t &, Layout_t layout){
    const Rectangle viewport = layout.viewport;
    guiFormatLabel(
        {
            viewport.x + UI_STYLE.framePadding,
            viewport.y + UI_STYLE.framePadding,
            100,
            UI_STYLE.rowHeight
        },
        "FPS: %d",
        GetFPS()
    );
}

}  // namespace AirbotSimulator::Editor
