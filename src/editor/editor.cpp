#include <editor/editor.h>
#include <editor/editorBackend.h>

namespace AirbotSimulator::Editor {

Editor_t::Editor_t()
    : backend(createEditorBackend()) {
}

Editor_t::~Editor_t() = default;

void Editor_t::update(Simulation::World_t& world, Layout_t layout) {
    backend->update(world, layout);
}

}  // namespace AirbotSimulator::Editor
