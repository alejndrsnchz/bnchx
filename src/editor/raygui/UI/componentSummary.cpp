#include "componentSummary.h"
#include "GUI.h"
#include "panelLayout.h"

#include "../../../engine/ecs/components/componentCatalog.h"
#include "../../../engine/ecs/components/heatSource.h"
#include "../../../engine/ecs/components/sensor.h"
#include "../../../engine/ecs/components/sprite.h"
#include "../../../engine/ecs/components/transform.h"
#include "../../../engine/ecs/components/velocity.h"

#include <array>

namespace {

using SummaryDrawer = void (*)(World_t&, Entity_t, PanelLayout_t&);

template <typename Component, typename Formatter>
void drawIfPresent(
    World_t& world,
    Entity_t entity,
    PanelLayout_t& layout,
    Formatter formatter
) {
    if (!world.hasComponent<Component>(entity)) return;
    formatter(world.getComponent<Component>(entity), layout);
}

void drawTransformSummary(
    World_t& world,
    Entity_t entity,
    PanelLayout_t& layout
) {
    drawIfPresent<Transform_t>(
        world,
        entity,
        layout,
        [&](const auto& value, PanelLayout_t& panel) {
            guiFormatLabel(panel.row(), "Transform: %.0f, %.0f", value.x, value.y);
        }
    );
}

void drawVelocitySummary(
    World_t& world,
    Entity_t entity,
    PanelLayout_t& layout
) {
    drawIfPresent<Velocity_t>(
        world,
        entity,
        layout,
        [&](const auto& value, PanelLayout_t& panel) {
            guiFormatLabel(panel.row(), "Velocity: %+.1f, %+.1f", value.vx, value.vy);
        }
    );
}

void drawSpriteSummary(
    World_t& world,
    Entity_t entity,
    PanelLayout_t& layout
) {
    drawIfPresent<Sprite_t>(
        world,
        entity,
        layout,
        [&](const auto& value, PanelLayout_t& panel) {
            guiFormatLabel(panel.row(), "Sprite: scale %.1f", value.scale);
        }
    );
}

void drawHeatSourceSummary(
    World_t& world,
    Entity_t entity,
    PanelLayout_t& layout
) {
    drawIfPresent<HeatSource_t>(
        world,
        entity,
        layout,
        [&](const auto& value, PanelLayout_t& panel) {
            guiFormatLabel(panel.row(), "Heat: %.0f", value.heat);
        }
    );
}

template <typename Reading>
void drawSensorSummary(
    World_t& world,
    Entity_t entity,
    PanelLayout_t& layout,
    const char* label
) {
    drawIfPresent<Sensor_t<Reading>>(
        world,
        entity,
        layout,
        [&](const auto& value, PanelLayout_t& panel) {
            guiFormatLabel(panel.row(), "%s: %.1f", label, value.data);
        }
    );
}

constexpr std::array<SummaryDrawer, static_cast<std::size_t>(
    ComponentID::Count
)> SUMMARY_DRAWERS = {{
    drawTransformSummary,
    drawVelocitySummary,
    drawSpriteSummary,
    drawHeatSourceSummary,
    [](World_t& world, Entity_t entity, PanelLayout_t& layout) {
        drawSensorSummary<Temperature_t>(world, entity, layout, "Temperature");
    },
    [](World_t& world, Entity_t entity, PanelLayout_t& layout) {
        drawSensorSummary<Humidity_t>(world, entity, layout, "Humidity");
    },
    [](World_t& world, Entity_t entity, PanelLayout_t& layout) {
        drawSensorSummary<Pressure_t>(world, entity, layout, "Pressure");
    },
    [](World_t& world, Entity_t entity, PanelLayout_t& layout) {
        drawSensorSummary<CO2_t>(world, entity, layout, "CO2");
    },
    [](World_t& world, Entity_t entity, PanelLayout_t& layout) {
        drawSensorSummary<CO_t>(world, entity, layout, "CO");
    }
}};

std::size_t summaryRowCount(World_t& world, Entity_t entity) {
    std::size_t rows = 0;
    const ComponentMask mask = world.getMask(entity);

    for (const auto& info : componentCatalog) {
        if (!mask.test(static_cast<std::size_t>(info.id))) continue;
        ++rows;
    }

    return rows;
}

} // namespace

void drawComponentSummary(
    World_t& world,
    Entity_t entity,
    Rectangle bounds,
    Vector2& scroll
) {
    const std::size_t rows = summaryRowCount(world, entity);
    PanelLayout_t layout(
        bounds,
        "Summary",
        UI_STYLE.contentHeight(rows),
        scroll
    );

    const ComponentMask mask = world.getMask(entity);
    for (const auto& info : componentCatalog) {
        const auto index = static_cast<std::size_t>(info.id);
        if (!mask.test(index)) continue;
        SUMMARY_DRAWERS[index](world, entity, layout);
    }
}
