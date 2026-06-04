#include "render.h"
#include <raylib.h>
#include "../resources/resourceManager.h"
#include "../ecs/components/transform.h"
#include "../ecs/components/sprite.h"


RenderSystem_t::RenderSystem_t(size_t wnWd, size_t wnHt, char *nm) 
: screenWidht(wnWd), screenHeight(wnHt) {
    SetConfigFlags(FLAG_WINDOW_MAXIMIZED);
    InitWindow(0, 0, nm);
    SetTargetFPS(60);
}
void RenderSystem_t::update(World_t &world, ResourceManager_t &resource, Rectangle viewport) {
    BeginDrawing();
    ClearBackground({29, 32, 33, 255});
    BeginScissorMode(viewport.x, viewport.y, viewport.width, viewport.height);
    world.each<Transform_t>([&](Entity_t entity, Transform_t &transform) {
    if (!world.hasComponent<Sprite_t>(entity))
        return;
    auto spriteComponent = world.getComponent<Sprite_t>(entity);
    auto &sprite = resource.getTexture(spriteComponent.textureID);
    DrawTextureEx(sprite,{ transform.x, transform.y}, 0.f, spriteComponent.scale, WHITE);
    //std::cout << "render entity: " << entity << " at: " << transform.x << " " << transform.y << "\n";
    });
    
    EndScissorMode();
    EndDrawing();
}

void RenderSystem_t::close(){
    CloseWindow();
}

Layout_t Layout_t::compute() {
    float sw = GetScreenWidth();
    float sh = GetScreenHeight();
    float bottomBar = 160.f;
    return {
        {0,       0, 200,      sh - bottomBar},
        {200,     0, sw - 400, sh - bottomBar},
        {sw - 200, 0, 200,     sh - bottomBar}
    };
}
