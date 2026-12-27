#pragma once

#include <engine/core/mathTypes.h>

#include <raylib.h>

namespace bnchx::Render {

inline Vector2 toRaylib(Core::Vect2_t value) {
    return {value.x, value.y};
}

inline Rectangle toRaylib(Core::Bound_t value) {
    return {value.x, value.y, value.width, value.height};
}

}  // namespace bnchx::Render
