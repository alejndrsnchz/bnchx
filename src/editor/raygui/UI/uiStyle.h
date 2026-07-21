#pragma once

#include <algorithm>
#include <cstddef>

namespace AirbotSimulator::Editor {

struct UIStyle_t {
    float framePadding = 4.0f;
    float panelPadding = 4.0f;
    float rowHeight = 16.0f;
    float titleHeight = 17.0f;
    float topBarHeight = 22.0f;
    float labelWidth = 38.0f;
    float scrollbarReserve = 12.0f;
    float foldoutHeaderHeight = 16.0f;
    float dockGap = 4.0f;

    float hierarchyWidthRatio = 0.14f;
    float inspectorWidthRatio = 0.18f;
    float logHeightRatio = 0.15f;
    float hierarchyMinWidth = 168.0f;
    float hierarchyMaxWidth = 240.0f;
    float inspectorMinWidth = 190.0f;
    float inspectorMaxWidth = 300.0f;
    float logMinHeight = 92.0f;
    float logMaxHeight = 180.0f;

    constexpr float contentHeight(std::size_t rows) const {
        if (rows == 0) {
            return 2.0f * panelPadding;
        }

        return 2.0f * panelPadding
            + static_cast<float>(rows) * rowHeight
            + static_cast<float>(rows - 1) * dockGap;
    }

    constexpr float clampWidth(
        float screenWidth,
        float ratio,
        float min,
        float max
    ) const {
        return std::clamp(screenWidth * ratio, min, max);
    }

    constexpr float clampHeight(
        float screenHeight,
        float ratio,
        float min,
        float max
    ) const {
        return std::clamp(screenHeight * ratio, min, max);
    }
};

inline constexpr UIStyle_t UI_STYLE{};

}  // namespace AirbotSimulator::Editor
