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
void RenderSystem_t::draw(World_t &world, ResourceManager_t &resource, Rectangle viewport) {
    BeginScissorMode(viewport.x, viewport.y, viewport.width, viewport.height);
    world.each<Transform_t>([&](Entity_t entity, Transform_t &transform) {
    if (!world.hasComponent<Sprite_t>(entity))
        return;
    auto spriteComponent = world.getComponent<Sprite_t>(entity);
    auto &sprite = resource.getTexture(spriteComponent.textureID);
    float w = sprite.width * spriteComponent.scale;
    float h = sprite.height * spriteComponent.scale;
    DrawTextureEx(sprite, {transform.x - w/2, transform.y - h/2}, 0.f, spriteComponent.scale, WHITE);
    });
    
    EndScissorMode();
}

void RenderSystem_t::close(){
    CloseWindow();
}
