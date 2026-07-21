#pragma once
#include <raylib.h>
#include <simulation/world.h>
#include <editor/raygui/UI/panelLayout.h>

namespace AirbotSimulator::Editor {

std::size_t componentEditorRowCount(ECS::ComponentID component);

void drawComponentEditorBody(
    Simulation::World_t& world,
    ECS::Entity_t entity,
    ECS::ComponentID component,
    PanelLayout_t& layout
);

void drawComponentEditor(
    Simulation::World_t& world,
    ECS::Entity_t entity,
    ECS::ComponentID component,
    Rectangle bounds,
    Vector2& scroll
);

}  // namespace AirbotSimulator::Editor
