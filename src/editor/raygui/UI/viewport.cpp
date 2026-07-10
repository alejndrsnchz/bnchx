#include "GUI.h"
#include "viewport.h"
#include "uiStyle.h"

void Viewport::update(World_t &, Layout_t layout){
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
