#include <editor/raygui/UI/componentEditors.h>
#include <editor/raygui/UI/GUI.h>
#include <editor/raygui/UI/panelLayout.h>

#include <engine/ecs/components/componentCatalog.h>
#include <engine/ecs/components/heatSource.h>
#include <engine/ecs/components/sensor.h>
#include <engine/ecs/components/sprite.h>
#include <engine/ecs/components/transform.h>
#include <engine/ecs/components/velocity.h>

#include <array>
#include <string>

namespace AirbotSimulator::Editor {

namespace {

using ComponentEditor = void (*)(Simulation::World_t&, ECS::Entity_t, PanelLayout_t&);

struct ComponentEditorEntry {
    ComponentEditor draw;
    std::size_t rows;
};

void drawTransform(
    Simulation::World_t& world,
    ECS::Entity_t entity,
    PanelLayout_t& layout
) {
    auto& transform = world.getComponent<ECS::Transform_t>(entity);
    guiFloatSlider(
        layout.controlRow(),
        "X %.1f", &transform.x, -1000.0f, 2000.0f
    );
    guiFloatSlider(
        layout.controlRow(),
        "Y %.1f", &transform.y, -1000.0f, 2000.0f
    );
}

void drawVelocity(
    Simulation::World_t& world,
    ECS::Entity_t entity,
    PanelLayout_t& layout
) {
    auto& velocity = world.getComponent<ECS::Velocity_t>(entity);
    guiFloatSlider(
        layout.controlRow(),
        "X %.1f", &velocity.vx, -30.0f, 30.0f
    );
    guiFloatSlider(
        layout.controlRow(),
        "Y %.1f", &velocity.vy, -30.0f, 30.0f
    );
}

void drawSprite(Simulation::World_t& world, ECS::Entity_t entity, PanelLayout_t& layout) {
    auto& sprite = world.getComponent<ECS::Sprite_t>(entity);
    guiFloatSlider(
        layout.controlRow(),
        "Scale %.1f", &sprite.scale, 0.1f, 10.0f
    );
    guiFormatLabel(layout.row(), "Texture: %u", sprite.textureID);
}

void drawHeatSource(
    Simulation::World_t& world,
    ECS::Entity_t entity,
    PanelLayout_t& layout
) {
    auto& heatSource = world.getComponent<ECS::HeatSource_t>(entity);
    Rectangle checkbox = layout.row();
    checkbox.width = 14.0f;
    checkbox.height = 14.0f;
    GuiCheckBox(checkbox, "Active", &heatSource.active);
    guiFloatSlider(
        layout.controlRow(),
        "Temperature %.0f C", &heatSource.temperatureCelsius, -100.0f, 2000.0f
    );
    guiFloatSlider(
        layout.controlRow(),
        "Radius %.0f", &heatSource.influenceRadius, 0.1f, 1000.0f
    );
    guiFloatSlider(
        layout.controlRow(),
        "Falloff %.1f", &heatSource.falloffExponent, 0.1f, 8.0f
    );
}

template <typename Reading>
void drawSensor(Simulation::World_t& world, ECS::Entity_t entity, PanelLayout_t& layout) {
    auto& sensor = world.getComponent<ECS::Sensor_t<Reading>>(entity);
    Rectangle checkbox = layout.row();
    checkbox.width = 14.0f;
    checkbox.height = 14.0f;
    GuiCheckBox(checkbox, "Active", &sensor.active);
    guiFormatLabel(layout.row(), "Value: %.2f", sensor.data);
}

constexpr std::array<ComponentEditorEntry, static_cast<std::size_t>(
    ECS::ComponentID::Count
)> COMPONENT_EDITORS = {{
    {drawTransform, 2},
    {drawVelocity, 2},
    {drawSprite, 2},
    {drawHeatSource, 4},
    {drawSensor<ECS::Temperature_t>, 2},
    {drawSensor<ECS::Humidity_t>, 2},
    {drawSensor<ECS::Pressure_t>, 2},
    {drawSensor<ECS::CO2_t>, 2},
    {drawSensor<ECS::CO_t>, 2}
}};

} // namespace

std::size_t componentEditorRowCount(ECS::ComponentID component) {
    const auto index = static_cast<std::size_t>(component);
    if (index >= COMPONENT_EDITORS.size()) return 0;

    const ECS::ComponentInfo& info = ECS::componentCatalog[index];
    return COMPONENT_EDITORS[index].rows + (info.editable ? 0 : 1);
}

void drawComponentEditorBody(
    Simulation::World_t& world,
    ECS::Entity_t entity,
    ECS::ComponentID component,
    PanelLayout_t& layout
) {
    const auto index = static_cast<std::size_t>(component);
    if (index >= COMPONENT_EDITORS.size()) return;

    const ECS::ComponentInfo& info = ECS::componentCatalog[index];
    const auto& editor = COMPONENT_EDITORS[index];

    if (!info.editable) {
        GuiLabel(layout.row(), "Read only");
        GuiDisable();
    }

    editor.draw(world, entity, layout);

    if (!info.editable) GuiEnable();
}

void drawComponentEditor(
    Simulation::World_t& world,
    ECS::Entity_t entity,
    ECS::ComponentID component,
    Rectangle bounds,
    Vector2& scroll
) {
    const auto index = static_cast<std::size_t>(component);
    if (index >= COMPONENT_EDITORS.size()) return;

    const ECS::ComponentInfo& info = ECS::componentCatalog[index];
    const std::string title(info.name);
    PanelLayout_t layout(
        bounds,
        title.c_str(),
        UI_STYLE.contentHeight(componentEditorRowCount(component)),
        scroll
    );
    drawComponentEditorBody(world, entity, component, layout);
}

}  // namespace AirbotSimulator::Editor
