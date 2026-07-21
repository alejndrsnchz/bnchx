#include <editor/editorBackend.h>

#include <editor/raygui/UI/hierarchy.h>
#include <editor/raygui/UI/inspector.h>
#include <editor/raygui/UI/log.h>
#include <editor/raygui/UI/topBar.h>
#include <editor/raygui/UI/viewport.h>

#include <engine/ecs/components/sprite.h>
#include <engine/ecs/components/transform.h>
#include <simulation/commands/commandManager.h>
#include <simulation/commands/createEntity.h>

#include <filesystem>
#include <memory>
#include <raygui.h>
#include <raylib.h>

namespace AirbotSimulator::Editor {

namespace {

bool loadEditorStyle(const std::filesystem::path& stylePath) {
    if (!FileExists(stylePath.string().c_str())) return false;

    GuiLoadStyle(stylePath.string().c_str());
    return true;
}

class RayguiEditorBackend final : public IEditorBackend {
public:
    RayguiEditorBackend();
    ~RayguiEditorBackend() override;

    void update(Simulation::World_t& world, Layout_t layout) override;

private:
    void getSelected(Simulation::World_t& world, Layout_t layout);

    ECS::Entity_t selected = 0;
    bool customStyleLoaded = false;
    Simulation::CommandManager_t commandManager;
    Inspector inspector;
    Hierarchy hierarchy;
    Viewport viewport;
    Log log;
    TopBar_t topBar;
};

RayguiEditorBackend::RayguiEditorBackend() {
    const std::filesystem::path assetDirectory =
        std::filesystem::path(GetApplicationDirectory()) / "assets";
    const std::filesystem::path stylePath = assetDirectory / "editor.rgs";

    customStyleLoaded = loadEditorStyle(stylePath);
    if (!customStyleLoaded) {
        TraceLog(
            LOG_WARNING,
            "Editor style not found: %s",
            stylePath.string().c_str()
        );
    }
}

RayguiEditorBackend::~RayguiEditorBackend() {
    if (customStyleLoaded) GuiLoadStyleDefault();
}

void RayguiEditorBackend::getSelected(Simulation::World_t& world, Layout_t layout) {
    ECS::Entity_t newSelected = 0;
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 mouse = GetMousePosition();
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

            if (CheckCollisionPointRec(mouse, layout.viewport) &&
                CheckCollisionPointRec(mouse, bounds)) {
                newSelected = entity;
            }
        });

        if (newSelected != 0) selected = newSelected;
    }
}

void RayguiEditorBackend::update(Simulation::World_t& world, Layout_t layout) {
    getSelected(world, layout);

    std::unique_ptr<Simulation::ICommand> command;
    if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
        auto createCommand = std::make_unique<Simulation::CreateEntityCommand>();
        const Vector2 mousePos = GetMousePosition();
        createCommand->position = {mousePos.x, mousePos.y};
        command = std::move(createCommand);
    }

    if (command) commandManager.execute(world, std::move(command));

    topBar.update(layout);
    inspector.update(world, layout, selected);
    viewport.update(world, layout);
    hierarchy.update(world, layout);
    log.update(world, layout, selected);
}

} // namespace

std::unique_ptr<IEditorBackend> createEditorBackend() {
    return std::make_unique<RayguiEditorBackend>();
}

}  // namespace AirbotSimulator::Editor
