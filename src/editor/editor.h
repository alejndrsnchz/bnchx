#pragma once

#include <simulation/world.h>
#include <editor/layout.h>

#include <memory>

namespace AirbotSimulator::Editor {

struct IEditorBackend;

struct Editor_t {
    Editor_t();
    ~Editor_t();

    void update(Simulation::World_t& world, Layout_t layout);

private:
    std::unique_ptr<IEditorBackend> backend;
};

}  // namespace AirbotSimulator::Editor
