#include <editor/raygui/UI/componentSummary.h>
#include <editor/raygui/UI/GUI.h>
#include <editor/raygui/UI/panelLayout.h>

#include <engine/ecs/components/componentCatalog.h>
#include <engine/ecs/components/heatSource.h>
#include <engine/ecs/components/sensor.h>
#include <engine/ecs/components/sprite.h>
#include <engine/ecs/components/transform.h>
#include <engine/ecs/components/velocity.h>

#include <array>

namespace AirbotSimulator::Editor {

namespace {

using SummaryDrawer = void (*)(Simulation::World_t&, ECS::Entity_t, PanelLayout_t&);

template <typename Component, typename Formatter>
void drawIfPresent(
    Simulation::World_t& world,
    ECS::Entity_t entity,
    PanelLayout_t& layout,
    Formatter formatter
) {
    if (!world.hasComponent<Component>(entity)) return;
    formatter(world.getComponent<Component>(entity), layout);
}

void drawTransformSummary(
    Simulation::World_t& world,
    ECS::Entity_t entity,
    PanelLayout_t& layout
) {
    drawIfPresent<ECS::Transform_t>(
        world,
        entity,
        layout,
        [&](const auto& value, PanelLayout_t& panel) {
            guiFormatLabel(panel.row(), "Transform: %.0f, %.0f", value.x, value.y);
        }
    );
}

void drawVelocitySummary(
    Simulation::World_t& world,
    ECS::Entity_t entity,
    PanelLayout_t& layout
) {
    drawIfPresent<ECS::Velocity_t>(
        world,
        entity,
        layout,
        [&](const auto& value, PanelLayout_t& panel) {
            guiFormatLabel(panel.row(), "Velocity: %+.1f, %+.1f", value.vx, value.vy);
        }
    );
}

void drawSpriteSummary(
    Simulation::World_t& world,
    ECS::Entity_t entity,
    PanelLayout_t& layout
) {
    drawIfPresent<ECS::Sprite_t>(
        world,
        entity,
        layout,
        [&](const auto& value, PanelLayout_t& panel) {
            guiFormatLabel(panel.row(), "Sprite: scale %.1f", value.scale);
        }
    );
}

void drawHeatSourceSummary(
    Simulation::World_t& world,
    ECS::Entity_t entity,
    PanelLayout_t& layout
) {
    drawIfPresent<ECS::HeatSource_t>(
        world,
        entity,
        layout,
        [&](const auto& value, PanelLayout_t& panel) {
            guiFormatLabel(
                panel.row(), "Source: %.0f C", value.temperatureCelsius
            );
        }
    );
}

template <typename Reading>
void drawSensorSummary(
    Simulation::World_t& world,
    ECS::Entity_t entity,
    PanelLayout_t& layout,
    const char* label
) {
    drawIfPresent<ECS::Sensor_t<Reading>>(
        world,
        entity,
        layout,
        [&](const auto& value, PanelLayout_t& panel) {
            guiFormatLabel(panel.row(), "%s: %.1f", label, value.data);
        }
    );
}

constexpr std::array<SummaryDrawer, static_cast<std::size_t>(
    ECS::ComponentID::Count
)> SUMMARY_DRAWERS = {{
    drawTransformSummary,
    drawVelocitySummary,
    drawSpriteSummary,
    drawHeatSourceSummary,
    [](Simulation::World_t& world, ECS::Entity_t entity, PanelLayout_t& layout) {
        drawSensorSummary<ECS::Temperature_t>(world, entity, layout, "Temperature");
    },
    [](Simulation::World_t& world, ECS::Entity_t entity, PanelLayout_t& layout) {
        drawSensorSummary<ECS::Humidity_t>(world, entity, layout, "Humidity");
    },
    [](Simulation::World_t& world, ECS::Entity_t entity, PanelLayout_t& layout) {
        drawSensorSummary<ECS::Pressure_t>(world, entity, layout, "Pressure");
    },
    [](Simulation::World_t& world, ECS::Entity_t entity, PanelLayout_t& layout) {
        drawSensorSummary<ECS::CO2_t>(world, entity, layout, "CO2");
    },
    [](Simulation::World_t& world, ECS::Entity_t entity, PanelLayout_t& layout) {
        drawSensorSummary<ECS::CO_t>(world, entity, layout, "CO");
    }
}};

std::size_t summaryRowCount(Simulation::World_t& world, ECS::Entity_t entity) {
    std::size_t rows = 0;
    const ECS::ComponentMask mask = world.getMask(entity);

    for (const auto& info : ECS::componentCatalog) {
        if (!mask.test(static_cast<std::size_t>(info.id))) continue;
        ++rows;
    }

    return rows;
}

} // namespace

void drawComponentSummary(
    Simulation::World_t& world,
    ECS::Entity_t entity,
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

    const ECS::ComponentMask mask = world.getMask(entity);
    for (const auto& info : ECS::componentCatalog) {
        const auto index = static_cast<std::size_t>(info.id);
        if (!mask.test(index)) continue;
        SUMMARY_DRAWERS[index](world, entity, layout);
    }
}

}  // namespace AirbotSimulator::Editor
