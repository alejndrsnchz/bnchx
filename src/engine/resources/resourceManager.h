#pragma once
#include <string>
#include <raylib.h>
#include <vector>
#include <cstdint>

namespace AirbotSimulator::Render {

struct ResourceManager_t{
    void init(std::vector<std::string> paths);
    void loadTexture(const std::string& path);
    Texture2D &getTexture(uint32_t id);
    std::vector<Texture2D> textures;
    void unload();
};

}  // namespace AirbotSimulator::Render
