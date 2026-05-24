#include "../engine/core/registry.h"
#include "../engine/ecs/entity.h"
#include "../engine/ecs/systems/movementSystem.h"
#include "../editor/editor.h"
#include "../engine/render/render.h"
#include "../engine/resources/resourceManager.h"
#include "../engine/ecs/components/components.h"

int main(void) {
    Registry_t registry{};
    Editor_t editor;
    ResourceManager_t resourceManager;
    RenderSystem_t render{900, 500, (char *)"Simulator"};
    resourceManager.init({"assets/bot.png"});

    Entity_t ent = 1;
    Entity_t ent2 = 2;

    addComponent<Transform_t>(registry, ent, {40.f, 40.f});
    addComponent<Velocity_t>(registry, ent, {5.f, 15.f});
    addComponent<Sprite_t>(registry, ent, {0, 3.f, 4, 0.1f, true});
    addComponent<Sprite_t>(registry, ent2, {0, 3.f, 4, 0.1f, true});
    addComponent<Velocity_t>(registry, ent2, {9.f, 2.f});
    addComponent<Transform_t>(registry, ent2, {90.f, 78.f});

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        movementSystem(registry, dt);
        editor.update(registry);
        render.update(registry, resourceManager);
    }
    return 0;
}
