#pragma once
#include "../../../simulation/world.h"
#include "panelLayout.h"

std::size_t componentEditorRowCount(ComponentID component);

void drawComponentEditorBody(
    World_t& world,
    Entity_t entity,
    ComponentID component,
    PanelLayout_t& layout
);

void drawComponentEditor(
    World_t& world,
    Entity_t entity,
    ComponentID component,
    Rectangle bounds,
    Vector2& scroll
);
