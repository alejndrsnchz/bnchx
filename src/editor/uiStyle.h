#pragma once

#include <algorithm>

namespace AirbotSimulator::Editor {

struct UIStyle_t {
    float topBarHeight = 22.0f;

    float hierarchyWidthRatio = 0.14f;
    float inspectorWidthRatio = 0.18f;
    float logHeightRatio = 0.15f;
    float hierarchyMinWidth = 168.0f;
    float hierarchyMaxWidth = 240.0f;
    float inspectorMinWidth = 190.0f;
    float inspectorMaxWidth = 300.0f;
    float logMinHeight = 92.0f;
    float logMaxHeight = 180.0f;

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
