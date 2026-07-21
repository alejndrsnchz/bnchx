#include <editor/layout.h>
#include <editor/raygui/UI/uiStyle.h>

#include <algorithm>

namespace AirbotSimulator::Editor {

Layout_t Layout_t::compute() {
    const float sw = static_cast<float>(GetScreenWidth());
    const float sh = static_cast<float>(GetScreenHeight());
    const float topBarHeight = std::min(UI_STYLE.topBarHeight, sh);
    const float bodyHeight = std::max(0.0f, sh - topBarHeight);

    float hierarchyWidth = UI_STYLE.clampWidth(
        sw,
        UI_STYLE.hierarchyWidthRatio,
        UI_STYLE.hierarchyMinWidth,
        UI_STYLE.hierarchyMaxWidth
    );
    float inspectorWidth = UI_STYLE.clampWidth(
        sw,
        UI_STYLE.inspectorWidthRatio,
        UI_STYLE.inspectorMinWidth,
        UI_STYLE.inspectorMaxWidth
    );
    const float logMinHeight = std::min(UI_STYLE.logMinHeight, bodyHeight);
    const float logMaxHeight = std::max(
        logMinHeight,
        std::min(UI_STYLE.logMaxHeight, bodyHeight)
    );
    float logHeight = UI_STYLE.clampHeight(
        bodyHeight,
        UI_STYLE.logHeightRatio,
        logMinHeight,
        logMaxHeight
    );

    const float maximumDockWidth = sw * 0.8f;
    const float dockWidth = hierarchyWidth + inspectorWidth;
    if (dockWidth > maximumDockWidth && dockWidth > 0.0f) {
        const float scale = maximumDockWidth / dockWidth;
        hierarchyWidth *= scale;
        inspectorWidth *= scale;
    }
    logHeight = std::min(logHeight, bodyHeight * 0.45f);
    const float dockHeight = std::max(0.0f, bodyHeight - logHeight);
    const float dockY = topBarHeight;

    return {
        {0, 0, sw, topBarHeight},
        {0, dockY, hierarchyWidth, dockHeight},
        {
            hierarchyWidth,
            dockY,
            sw - hierarchyWidth - inspectorWidth,
            dockHeight
        },
        {
            sw - inspectorWidth,
            dockY,
            inspectorWidth,
            dockHeight
        },
        {0, dockY + dockHeight, sw, logHeight}
    };
}

}  // namespace AirbotSimulator::Editor
