#include <editor/raygui/UI/hierarchy.h>
#include <editor/raygui/UI/GUI.h>
#include <editor/raygui/UI/panelLayout.h>
#include <engine/ecs/components/transform.h>

namespace AirbotSimulator::Editor {

void Hierarchy::update(Simulation::World_t &world, Layout_t layout) {
    std::size_t entityCount = 0;
    world.each<ECS::Transform_t>([&](ECS::Entity_t, ECS::Transform_t&) {
        ++entityCount;
    });

    PanelLayout_t panel(
        layout.hierarchy,
        "Hierarchy",
        UI_STYLE.contentHeight(entityCount),
        scroll
    );
    world.each<ECS::Transform_t>([&](ECS::Entity_t entity, ECS::Transform_t&) {
        guiFormatLabel(panel.row(), "Entity %u", entity);
    });
}

}  // namespace AirbotSimulator::Editor
