#include "inspector.h"
#include "componentEditors.h"
#include "componentSummary.h"
#include "GUI.h"
#include "panelLayout.h"

#include "../../../engine/ecs/components/componentCatalog.h"

#include <array>
#include <string>

namespace {

constexpr std::size_t COMPONENT_COUNT =
    static_cast<std::size_t>(ComponentID::Count);

struct VisibleComponentList {
    std::array<ComponentID, COMPONENT_COUNT> ids{};
    std::size_t count = 0;
};

VisibleComponentList buildVisibleComponentList(World_t& world, Entity_t entity) {
    VisibleComponentList list;
    const ComponentMask mask = world.getMask(entity);

    for (const auto& info : componentCatalog) {
        const auto index = static_cast<std::size_t>(info.id);
        if (!mask.test(index)) continue;
        list.ids[list.count++] = info.id;
    }

    return list;
}

std::string foldoutLabel(const ComponentInfo& info, bool open) {
    return std::string(open ? "v " : "> ") + std::string(info.name);
}

} // namespace

void Inspector::update(World_t &world, Layout_t layout, Entity_t selected) {
    PanelLayout_t panel(layout.inspector, "Inspector");

    if (selected == 0) {
        inspectedEntity = 0;
        summaryScroll = {};
        GuiLabel(panel.row(), "No entity selected");
        return;
    }

    if (selected != inspectedEntity) {
        inspectedEntity = selected;
        summaryScroll = {};
    }

    const VisibleComponentList components =
        buildVisibleComponentList(world, selected);

    guiFormatLabel(panel.row(), "Entity %u", selected);
    drawComponentSummary(
        world,
        selected,
        panel.row(UI_STYLE.contentHeight(components.count)),
        summaryScroll
    );

    if (components.count == 0) {
        GuiLabel(panel.row(), "No components");
        return;
    }

    for (std::size_t i = 0; i < components.count; ++i) {
        const ComponentID component = components.ids[i];
        const auto index = static_cast<std::size_t>(component);
        const ComponentInfo& info = world.getComponentInfo(component);
        bool& open = componentOpen[index];

        const std::string label = foldoutLabel(info, open);
        if (GuiButton(panel.row(UI_STYLE.foldoutHeaderHeight), label.c_str())) {
            open = !open;
        }

        if (!open) continue;

        const std::size_t rows = componentEditorRowCount(component);
        PanelLayout_t body(
            panel.row(UI_STYLE.contentHeight(rows)),
            "",
            UI_STYLE
        );
        drawComponentEditorBody(world, selected, component, body);
    }
}
