#pragma once
#include <editor/raygui/UI/uiStyle.h>

#include <raygui.h>

namespace AirbotSimulator::Editor {

class PanelLayout_t {
public:
    PanelLayout_t(
        Rectangle bounds,
        const char* title,
        const UIStyle_t& style = UI_STYLE
    );

    PanelLayout_t(
        Rectangle bounds,
        const char* title,
        float contentHeight,
        Vector2& scroll,
        const UIStyle_t& style = UI_STYLE
    );

    ~PanelLayout_t();

    PanelLayout_t(const PanelLayout_t&) = delete;
    PanelLayout_t& operator=(const PanelLayout_t&) = delete;

    Rectangle row(float height = 0.0f);
    Rectangle controlRow(float height = 0.0f);

private:
    const UIStyle_t& style;
    float cursorX = 0.0f;
    float cursorY = 0.0f;
    float contentWidth = 0.0f;
    bool clipping = false;
};

}  // namespace AirbotSimulator::Editor
