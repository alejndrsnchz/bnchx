#include <editor/raygui/UI/topBar.h>

#include <editor/raygui/UI/GUI.h>
#include <editor/raygui/UI/uiStyle.h>

#include <array>

namespace AirbotSimulator::Editor {

namespace {

constexpr std::array<const char*, 5> MENU_ITEMS = {
    "File",
    "Edit",
    "View",
    "Window",
    "Help"
};

} // namespace

void TopBar_t::update(Layout_t layout) {
    const Rectangle bar = layout.topBar;
    GuiPanel(bar, nullptr);

    const float y = bar.y + (bar.height - UI_STYLE.rowHeight) * 0.5f;
    const float spacing = 4.0f;
    const float buttonWidth = 62.0f;
    float x = bar.x + UI_STYLE.framePadding;

    for (const char* item : MENU_ITEMS) {
        Rectangle button = {x, y, buttonWidth, UI_STYLE.rowHeight};
        GuiButton(button, item);
        x += buttonWidth + spacing;
    }

    guiFormatLabel(
        {
            bar.x + bar.width * 0.5f - 80.0f,
            y,
            160.0f,
            UI_STYLE.rowHeight
        },
        "Simulation"
    );

    guiFormatLabel(
        {
            bar.x + bar.width - 180.0f,
            y,
            170.0f,
            UI_STYLE.rowHeight
        },
        "Scene / Editor"
    );
}

}  // namespace AirbotSimulator::Editor
