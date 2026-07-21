#pragma once

#include <simulation/world.h>
#include <editor/layout.h>

#include <memory>

namespace AirbotSimulator::Editor {

struct IEditorBackend {
    virtual ~IEditorBackend() = default;
    virtual void update(Simulation::World_t& world, Layout_t layout) = 0;
};

std::unique_ptr<IEditorBackend> createEditorBackend();

}  // namespace AirbotSimulator::Editor
