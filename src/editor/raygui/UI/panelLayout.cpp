#include <editor/raygui/UI/panelLayout.h>

#include <algorithm>

namespace AirbotSimulator::Editor {

PanelLayout_t::PanelLayout_t(
    Rectangle bounds,
    const char* title,
    const UIStyle_t& style
) : style(style) {
    GuiPanel(bounds, title);
    cursorX = bounds.x + style.panelPadding;
    cursorY = bounds.y + style.titleHeight + style.panelPadding;
    contentWidth = std::max(0.0f, bounds.width - 2.0f * style.panelPadding);
}

PanelLayout_t::PanelLayout_t(
    Rectangle bounds,
    const char* title,
    float requestedContentHeight,
    Vector2& scroll,
    const UIStyle_t& style
) : style(style) {
    Rectangle view{};
    const Rectangle content = {
        bounds.x,
        bounds.y,
        std::max(0.0f, bounds.width - style.scrollbarReserve),
        std::max(requestedContentHeight, 1.0f)
    };

    GuiScrollPanel(bounds, title, content, &scroll, &view);
    BeginScissorMode(
        static_cast<int>(view.x),
        static_cast<int>(view.y),
        static_cast<int>(view.width),
        static_cast<int>(view.height)
    );
    clipping = true;

    cursorX = view.x + scroll.x + style.panelPadding;
    cursorY = view.y + scroll.y + style.panelPadding;
    contentWidth = std::max(0.0f, view.width - 2.0f * style.panelPadding);
}

PanelLayout_t::~PanelLayout_t() {
    if (clipping) EndScissorMode();
}

Rectangle PanelLayout_t::row(float height) {
    if (height <= 0.0f) height = style.rowHeight;

    const Rectangle result = {
        cursorX,
        cursorY,
        contentWidth,
        height
    };
    cursorY += height + style.dockGap;
    return result;
}

Rectangle PanelLayout_t::controlRow(float height) {
    Rectangle result = row(height);
    result.x += style.labelWidth;
    result.width = std::max(0.0f, result.width - style.labelWidth);
    return result;
}

}  // namespace AirbotSimulator::Editor
