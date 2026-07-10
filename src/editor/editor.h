#pragma once

#include "../simulation/world.h"
#include "layout.h"

#include <memory>

struct IEditorBackend;

struct Editor_t {
    Editor_t();
    ~Editor_t();

    void update(World_t& world, Layout_t layout);

private:
    std::unique_ptr<IEditorBackend> backend;
};
