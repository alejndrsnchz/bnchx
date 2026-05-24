#include "render.h"
#include <raylib.h>
#include "../resources/resourceManager.h"

RenderSystem_t::RenderSystem_t(size_t wnWd, size_t wnHt, char *nm)
    : screenWidht(wnWd), screenHeight(wnHt) {
  InitWindow(screenWidht, screenHeight, nm);
  SetTargetFPS(60);
}
void RenderSystem_t::update(Registry_t &registry, ResourceManager_t &resource) {

    BeginDrawing();
    ClearBackground({29, 32, 33, 255});
    each<Transform_t>(registry, [&](Entity_t entity, Transform_t &transform) {
    if (!hasComponent<Sprite_t>(registry, entity))
        return;
    auto spriteComponent = getComponent<Sprite_t>(registry, entity);
    auto &sprite = resource.getTexture(spriteComponent.textureID);
    DrawTextureEx(sprite,{ transform.x, transform.y}, 0.f, spriteComponent.scale, WHITE);
    });
    EndDrawing();
}
RenderSystem_t::~RenderSystem_t() { CloseWindow(); }
