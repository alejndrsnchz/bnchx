#include "world.h"
#include "../resources/resourceManager.h"
#include "../render/render.h"
#include "../editor/editor.h"
#include "pipeline.h"


struct Simulation_t {
    void init();
    void run();
    void shutdown();
private:
    Rectangle viewport;
    World_t world;
    ResourceManager_t resources;
    RenderSystem_t render;
    Editor_t editor;
    SystemPipeline_t systems;
};
