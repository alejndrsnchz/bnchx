#include <editor/raygui/UI/GUI.h>
#include <editor/raygui/UI/log.h>
#include <editor/raygui/UI/panelLayout.h>

namespace AirbotSimulator::Editor {

void Log::update(Simulation::World_t &, Layout_t layout, ECS::Entity_t selected) {
    PanelLayout_t panel(
        layout.log,
        "Log",
        UI_STYLE.contentHeight(2),
        scroll
    );
    guiFormatLabel(panel.row(), "Selected: %u", selected);
    guiFormatLabel(panel.row(), "Entities update through World");
}

}  // namespace AirbotSimulator::Editor
