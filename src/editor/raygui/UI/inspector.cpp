#include <editor/raygui/UI/inspector.h>
#include <editor/raygui/UI/componentEditors.h>
#include <editor/raygui/UI/componentSummary.h>
#include <editor/raygui/UI/GUI.h>
#include <editor/raygui/UI/panelLayout.h>

#include <engine/ecs/components/componentCatalog.h>

#include <array>
#include <string>

namespace AirbotSimulator::Editor {

namespace {

constexpr std::size_t COMPONENT_COUNT =
    static_cast<std::size_t>(ECS::ComponentID::Count);

struct VisibleComponentList {
    std::array<ECS::ComponentID, COMPONENT_COUNT> ids{};
    std::size_t count = 0;
};

VisibleComponentList buildVisibleComponentList(Simulation::World_t& world, ECS::Entity_t entity) {
    VisibleComponentList list;
    const ECS::ComponentMask mask = world.getMask(entity);

    for (const auto& info : ECS::componentCatalog) {
        const auto index = static_cast<std::size_t>(info.id);
        if (!mask.test(index)) continue;
        list.ids[list.count++] = info.id;
    }

    return list;
}

std::string foldoutLabel(const ECS::ComponentInfo& info, bool open) {
    return std::string(open ? "v " : "> ") + std::string(info.name);
}

} // namespace

void Inspector::update(Simulation::World_t &world, Layout_t layout, ECS::Entity_t selected) {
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
        const ECS::ComponentID component = components.ids[i];
        const auto index = static_cast<std::size_t>(component);
        const ECS::ComponentInfo& info = world.getComponentInfo(component);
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

}  // namespace AirbotSimulator::Editor
