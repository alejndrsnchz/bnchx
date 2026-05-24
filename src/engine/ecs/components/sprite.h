#pragma once
#include <cstdint>

struct Sprite_t{
    uint32_t textureID;
    float scale;
    int frameCount;
    float frameTime;
    bool loop;
};
