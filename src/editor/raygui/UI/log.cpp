#include "GUI.h"
#include "log.h"
#include "panelLayout.h"

void Log::update(World_t &, Layout_t layout, Entity_t selected) {
    PanelLayout_t panel(
        layout.log,
        "Log",
        UI_STYLE.contentHeight(2),
        scroll
    );
    guiFormatLabel(panel.row(), "Selected: %u", selected);
    guiFormatLabel(panel.row(), "Entities update through World");
}
