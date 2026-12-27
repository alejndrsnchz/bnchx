#include <editor/editorBackend.h>

#include <engine/ecs/components/componentCatalog.h>
#include <engine/ecs/components/heatSource.h>
#include <engine/ecs/components/sensor.h>
#include <engine/ecs/components/sprite.h>
#include <engine/ecs/components/transform.h>
#include <engine/ecs/components/velocity.h>
#include <simulation/commands/commandManager.h>
#include <simulation/commands/createEntity.h>

#include <array>
#include <imgui.h>
#include <memory>
#include <raylib.h>
#include <rlImGui.h>

namespace AirbotSimulator::Editor {

namespace {

constexpr std::size_t COMPONENT_COUNT =
    static_cast<std::size_t>(ECS::ComponentID::Count);

using ComponentEditor = void (*)(Simulation::World_t&, ECS::Entity_t);
using ComponentSummary = void (*)(Simulation::World_t&, ECS::Entity_t);

struct VisibleComponentList {
    std::array<ECS::ComponentID, COMPONENT_COUNT> ids{};
    std::size_t count = 0;
};

VisibleComponentList buildVisibleComponents(Simulation::World_t& world, ECS::Entity_t entity) {
    VisibleComponentList list;
    const ECS::ComponentMask mask = world.getMask(entity);

    for (const auto& info : ECS::componentCatalog) {
        const auto index = static_cast<std::size_t>(info.id);
        if (!mask.test(index)) continue;
        list.ids[list.count++] = info.id;
    }

    return list;
}

void drawTransformEditor(Simulation::World_t& world, ECS::Entity_t entity) {
    auto& transform = world.getComponent<ECS::Transform_t>(entity);
    ImGui::DragFloat("X", &transform.x, 1.0f, -1000.0f, 2000.0f, "%.1f");
    ImGui::DragFloat("Y", &transform.y, 1.0f, -1000.0f, 2000.0f, "%.1f");
}

void drawVelocityEditor(Simulation::World_t& world, ECS::Entity_t entity) {
    auto& velocity = world.getComponent<ECS::Velocity_t>(entity);
    ImGui::DragFloat("X", &velocity.vx, 0.1f, -30.0f, 30.0f, "%.1f");
    ImGui::DragFloat("Y", &velocity.vy, 0.1f, -30.0f, 30.0f, "%.1f");
}

void drawSpriteEditor(Simulation::World_t& world, ECS::Entity_t entity) {
    auto& sprite = world.getComponent<ECS::Sprite_t>(entity);
    ImGui::DragFloat("Scale", &sprite.scale, 0.1f, 0.1f, 10.0f, "%.1f");
    ImGui::Text("Texture: %u", sprite.textureID);
}

void drawHeatSourceEditor(Simulation::World_t& world, ECS::Entity_t entity) {
    auto& heatSource = world.getComponent<ECS::HeatSource_t>(entity);
    ImGui::Checkbox("Active", &heatSource.active);
    ImGui::DragFloat("Temperature (C)", &heatSource.temperatureCelsius,
                     1.0f, -100.0f, 2000.0f, "%.0f");
    ImGui::DragFloat("Influence radius", &heatSource.influenceRadius,
                     1.0f, 0.1f, 1000.0f, "%.0f");
    ImGui::DragFloat("Falloff exponent", &heatSource.falloffExponent,
                     0.1f, 0.1f, 8.0f, "%.1f");
}

template <typename Reading>
void drawSensorEditor(Simulation::World_t& world, ECS::Entity_t entity) {
    const auto& sensor = world.getComponent<ECS::Sensor_t<Reading>>(entity);
    ImGui::Text("Active: %s", sensor.active ? "true" : "false");
    ImGui::Text("Value: %.2f", sensor.data);
}

void drawTransformSummary(Simulation::World_t& world, ECS::Entity_t entity) {
    const auto& transform = world.getComponent<ECS::Transform_t>(entity);
    ImGui::Text("Transform: %.0f, %.0f", transform.x, transform.y);
}

void drawVelocitySummary(Simulation::World_t& world, ECS::Entity_t entity) {
    const auto& velocity = world.getComponent<ECS::Velocity_t>(entity);
    ImGui::Text("Velocity: %+.1f, %+.1f", velocity.vx, velocity.vy);
}

void drawSpriteSummary(Simulation::World_t& world, ECS::Entity_t entity) {
    const auto& sprite = world.getComponent<ECS::Sprite_t>(entity);
    ImGui::Text("Sprite: scale %.1f", sprite.scale);
}

void drawHeatSourceSummary(Simulation::World_t& world, ECS::Entity_t entity) {
    const auto& heatSource = world.getComponent<ECS::HeatSource_t>(entity);
    ImGui::Text("Source: %.0f C", heatSource.temperatureCelsius);
}

template <typename Reading>
void drawSensorSummary(Simulation::World_t& world, ECS::Entity_t entity) {
    const auto& sensor = world.getComponent<ECS::Sensor_t<Reading>>(entity);
    ImGui::Text("Sensor: %.1f", sensor.data);
}

constexpr std::array<ComponentEditor, COMPONENT_COUNT> COMPONENT_EDITORS = {{
    drawTransformEditor,
    drawVelocityEditor,
    drawSpriteEditor,
    drawHeatSourceEditor,
    drawSensorEditor<ECS::Temperature_t>,
    drawSensorEditor<ECS::Humidity_t>,
    drawSensorEditor<ECS::Pressure_t>,
    drawSensorEditor<ECS::CO2_t>,
    drawSensorEditor<ECS::CO_t>
}};

constexpr std::array<ComponentSummary, COMPONENT_COUNT> COMPONENT_SUMMARIES = {{
    drawTransformSummary,
    drawVelocitySummary,
    drawSpriteSummary,
    drawHeatSourceSummary,
    drawSensorSummary<ECS::Temperature_t>,
    drawSensorSummary<ECS::Humidity_t>,
    drawSensorSummary<ECS::Pressure_t>,
    drawSensorSummary<ECS::CO2_t>,
    drawSensorSummary<ECS::CO_t>
}};

void beginFixedPanel(const char* name, Rectangle bounds) {
    ImGui::SetNextWindowPos({bounds.x, bounds.y}, ImGuiCond_Always);
    ImGui::SetNextWindowSize({bounds.width, bounds.height}, ImGuiCond_Always);
    ImGui::Begin(
        name,
        nullptr,
        ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoCollapse
    );
}

class ImGuiEditorBackend final : public IEditorBackend {
public:
    ImGuiEditorBackend();
    ~ImGuiEditorBackend() override;

    void update(Simulation::World_t& world, Layout_t layout) override;

private:
    void updateSceneInput(Simulation::World_t& world, Layout_t layout);
    void drawMenuBar();
    void drawHierarchy(Simulation::World_t& world, Layout_t layout);
    void drawSceneOverlay(Layout_t layout);
    void drawInspector(Simulation::World_t& world, Layout_t layout);
    void drawLog(Layout_t layout);

    ECS::Entity_t selected = 0;
    Simulation::CommandManager_t commandManager;
};

ImGuiEditorBackend::ImGuiEditorBackend() {
    rlImGuiSetup(true);
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigWindowsMoveFromTitleBarOnly = true;
}

ImGuiEditorBackend::~ImGuiEditorBackend() {
    rlImGuiShutdown();
}

void ImGuiEditorBackend::updateSceneInput(Simulation::World_t& world, Layout_t layout) {
    const ImGuiIO& io = ImGui::GetIO();
    const Vector2 mouse = GetMousePosition();
    if (io.WantCaptureMouse || !CheckCollisionPointRec(mouse, layout.viewport)) {
        return;
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        ECS::Entity_t newSelected = 0;
        world.each<ECS::Transform_t>([&](ECS::Entity_t entity, ECS::Transform_t& transform) {
            if (!world.hasComponent<ECS::Sprite_t>(entity)) return;

            const auto& sprite = world.getComponent<ECS::Sprite_t>(entity);
            const float width = 32.0f * sprite.scale;
            const float height = 32.0f * sprite.scale;
            const Rectangle bounds = {
                transform.x - width / 2.0f,
                transform.y - height / 2.0f,
                width,
                height
            };

            if (CheckCollisionPointRec(mouse, bounds)) newSelected = entity;
        });

        if (newSelected != 0) selected = newSelected;
    }

    if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
        auto command = std::make_unique<Simulation::CreateEntityCommand>();
        command->position = {mouse.x, mouse.y};
        commandManager.execute(world, std::move(command));
    }
}

void ImGuiEditorBackend::drawMenuBar() {
    if (!ImGui::BeginMainMenuBar()) return;

    if (ImGui::BeginMenu("File")) {
        ImGui::MenuItem("New Scene", nullptr, false, false);
        ImGui::MenuItem("Open", nullptr, false, false);
        ImGui::MenuItem("Save", nullptr, false, false);
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Edit")) {
        ImGui::MenuItem("Undo", nullptr, false, false);
        ImGui::MenuItem("Redo", nullptr, false, false);
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("View")) {
        ImGui::MenuItem("Hierarchy", nullptr, true, false);
        ImGui::MenuItem("Inspector", nullptr, true, false);
        ImGui::MenuItem("Console", nullptr, true, false);
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Simulation")) {
        ImGui::MenuItem("Play", nullptr, false, false);
        ImGui::MenuItem("Pause", nullptr, false, false);
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Window")) {
        ImGui::MenuItem("Reset Layout", nullptr, false, false);
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Help")) {
        ImGui::MenuItem("About", nullptr, false, false);
        ImGui::EndMenu();
    }

    ImGui::EndMainMenuBar();
}

void ImGuiEditorBackend::drawHierarchy(Simulation::World_t& world, Layout_t layout) {
    beginFixedPanel("Hierarchy", layout.hierarchy);

    world.each<ECS::Transform_t>([&](ECS::Entity_t entity, ECS::Transform_t&) {
        const bool isSelected = selected == entity;
        if (ImGui::Selectable(TextFormat("Entity %u", entity), isSelected)) {
            selected = entity;
        }
    });

    ImGui::End();
}

void ImGuiEditorBackend::drawSceneOverlay(Layout_t layout) {
    ImGui::SetNextWindowPos(
        {layout.viewport.x + 8.0f, layout.viewport.y + 8.0f},
        ImGuiCond_Always
    );
    ImGui::SetNextWindowBgAlpha(0.35f);
    ImGui::Begin(
        "Scene",
        nullptr,
        ImGuiWindowFlags_NoDecoration |
            ImGuiWindowFlags_AlwaysAutoResize |
            ImGuiWindowFlags_NoSavedSettings |
            ImGuiWindowFlags_NoMove
    );
    ImGui::Text("FPS: %d", GetFPS());
    ImGui::End();
}

void ImGuiEditorBackend::drawInspector(Simulation::World_t& world, Layout_t layout) {
    beginFixedPanel("Inspector", layout.inspector);

    if (selected == 0) {
        ImGui::TextUnformatted("No entity selected");
        ImGui::End();
        return;
    }

    ImGui::Text("Entity %u", selected);
    ImGui::SeparatorText("Summary");

    const VisibleComponentList components =
        buildVisibleComponents(world, selected);
    const ECS::ComponentMask mask = world.getMask(selected);
    for (const auto& info : ECS::componentCatalog) {
        const auto index = static_cast<std::size_t>(info.id);
        if (!mask.test(index)) continue;
        COMPONENT_SUMMARIES[index](world, selected);
    }

    ImGui::SeparatorText("Components");
    for (std::size_t i = 0; i < components.count; ++i) {
        const ECS::ComponentID component = components.ids[i];
        const auto index = static_cast<std::size_t>(component);
        const ECS::ComponentInfo& info = world.getComponentInfo(component);

        if (!ImGui::CollapsingHeader(info.name.data())) continue;

        const bool enabled = info.editable;
        if (!enabled) ImGui::BeginDisabled();
        ImGui::PushID(static_cast<int>(index));
        COMPONENT_EDITORS[index](world, selected);
        ImGui::PopID();
        if (!enabled) ImGui::EndDisabled();
    }

    ImGui::End();
}

void ImGuiEditorBackend::drawLog(Layout_t layout) {
    beginFixedPanel("Console", layout.log);
    ImGui::Text("Selected: %u", selected);
    ImGui::TextUnformatted("Entities update through World");
    ImGui::End();
}

void ImGuiEditorBackend::update(Simulation::World_t& world, Layout_t layout) {
    rlImGuiBegin();

    updateSceneInput(world, layout);
    drawMenuBar();
    drawHierarchy(world, layout);
    drawSceneOverlay(layout);
    drawInspector(world, layout);
    drawLog(layout);

    rlImGuiEnd();
}

} // namespace

std::unique_ptr<IEditorBackend> createEditorBackend() {
    return std::make_unique<ImGuiEditorBackend>();
}

}  // namespace AirbotSimulator::Editor
