#include "render.h"
#include <raylib.h>

RenderSystem_t::RenderSystem_t(size_t wnWd, size_t wnHt, char *nm)
    : screenWidht(wnWd), screenHeight(wnHt) {
  InitWindow(screenWidht, screenHeight, nm);
  SetTargetFPS(60);
}
void RenderSystem_t::update(Registry_t &registry) {

  BeginDrawing();

  each<Transform_t>(registry, [&](Entity_t entity, Transform_t &transform) {
    DrawCircleV(Vector2{transform.x, transform.y}, 20, RED);
  });

  EndDrawing();
}
RenderSystem_t::~RenderSystem_t() { CloseWindow(); }
