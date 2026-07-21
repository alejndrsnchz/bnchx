#include <engine/render/render.h>
#include <raylib.h>
#include <engine/resources/resourceManager.h>
#include <engine/ecs/components/transform.h>
#include <engine/ecs/components/sprite.h>

namespace AirbotSimulator::Render {

RenderSystem_t::RenderSystem_t(ResourceManager_t& resources)
    : resources(resources) {
}

void RenderSystem_t::draw(Simulation::World_t& world, Rectangle viewport) {
    BeginScissorMode(viewport.x, viewport.y, viewport.width, viewport.height);
    world.each<ECS::Transform_t>([&](ECS::Entity_t entity, ECS::Transform_t &transform) {
    if (!world.hasComponent<ECS::Sprite_t>(entity))
        return;
    auto spriteComponent = world.getComponent<ECS::Sprite_t>(entity);
    auto &sprite = resources.getTexture(spriteComponent.textureID);
    float w = sprite.width * spriteComponent.scale;
    float h = sprite.height * spriteComponent.scale;
    DrawTextureEx(sprite, {transform.x - w/2, transform.y - h/2}, 0.f, spriteComponent.scale, WHITE);
    });
    
    EndScissorMode();
}

}  // namespace AirbotSimulator::Render
