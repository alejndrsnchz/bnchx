#pragma once

#include "../simulation/world.h"
#include "layout.h"

#include <memory>

struct IEditorBackend {
    virtual ~IEditorBackend() = default;
    virtual void update(World_t& world, Layout_t layout) = 0;
};

std::unique_ptr<IEditorBackend> createEditorBackend();
