#include "editor.h"
#include "editorBackend.h"

Editor_t::Editor_t()
    : backend(createEditorBackend()) {
}

Editor_t::~Editor_t() = default;

void Editor_t::update(World_t& world, Layout_t layout) {
    backend->update(world, layout);
}
