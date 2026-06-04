#include "editor.h"
#include "raygui.h"
#include "UI/GUI.h"

#include "../simulation/world.h"
#include "../engine/ecs/components/transform.h"
#include "../engine/ecs/components/velocity.h"
#include "../engine/ecs/components/sprite.h"
#include "../simulation/commands/modifyComponent.h"
#include "../simulation/commands/createEntity.h"
#include "../simulation/commands/modifyComponent.h"
#include "../simulation/commands/addComponent.h"
#include "render.h"

#include <memory>
#include <raylib.h>

bool IsPointInCircle(float px, float py, Transform_t &t, float radius) {
  float dx = px - t.x;
  float dy = py - t.y;
  return (dx * dx + dy * dy) <= radius * radius;
}


void Editor_t::getSelected(World_t &world) {
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 mouse = GetMousePosition();
        world.each<Transform_t>([&](Entity_t e, Transform_t &t) {
        if (!world.hasComponent<Sprite_t>(e)){return;}
        auto spriteComponent = world.getComponent<Sprite_t>(e);
            Rectangle bounds = { t.x, t.y, 32.f * spriteComponent.scale, 32.f * spriteComponent.scale };
            if (CheckCollisionPointRec(mouse, bounds)) {
                selected = e;
            }
        });
    }
}


void Editor_t::update(World_t &world, Layout_t layout) {
    getSelected(world);
    std::unique_ptr<ICommand> cmd;
    if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
        auto xcmd = std::make_unique<CreateEntityCommand>();
        Vector2 mousePos = GetMousePosition();
        xcmd->position = {mousePos.x, mousePos.y};
        std::cout << "viewport.x: " << layout.viewport.x << "\n";
        cmd = std::move(xcmd);
    }

    if (cmd) { commandManager.execute(world, std::move(cmd));}
    render(world, layout);
}

void Editor_t::render(World_t &world, Layout_t layout) {
    guiFormatLabel(Rectangle{GetRenderWidth()/2.f, GetRenderHeight()/2.f, 100, 20}, "FPS: %d", GetFPS());
    GuiPanel(Rectangle{725, 20, 150, 80}, "Velocity (transform)");
    if (selected == 0 || !world.hasComponent<Velocity_t>(selected) || !world.hasComponent<Transform_t>(selected)) {
    GuiLabel(Rectangle{730, 30, 100, 50}, "No entity selected");
    return;
    }
    auto &v = world.getComponent<Velocity_t>(selected);
    guiFormatLabel(Rectangle{725, 5, 50, 90}, "Ent->%d", selected);
    guiFloatSlider(Rectangle{725, 60, 80, 15}, "X->%.2f", &v.vx, -10, 30);
    guiFloatSlider(Rectangle{725, 80, 80, 15}, "Y->%.2f", &v.vy, -10, 30);
    ModifyComponentCommand cmd;
    cmd.oldValue = Velocity_t{v.vx, v.vy};
    cmd.newValue = Velocity_t{v.vx, v.vy};
    cmd.modifyFunc = [](World_t &world, Entity_t entity, std::any &value) {
        if (world.hasComponent<Velocity_t>(entity)) {
            world.getComponent<Velocity_t>(entity) = std::any_cast<Velocity_t>(value);
        }
    };
};
