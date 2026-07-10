#include "hierarchy.h"
#include "GUI.h"
#include "panelLayout.h"
#include "transform.h"

void Hierarchy::update(World_t &world, Layout_t layout) {
    std::size_t entityCount = 0;
    world.each<Transform_t>([&](Entity_t, Transform_t&) {
        ++entityCount;
    });

    PanelLayout_t panel(
        layout.hierarchy,
        "Hierarchy",
        UI_STYLE.contentHeight(entityCount),
        scroll
    );
    world.each<Transform_t>([&](Entity_t entity, Transform_t&) {
        guiFormatLabel(panel.row(), "Entity %u", entity);
    });
}
