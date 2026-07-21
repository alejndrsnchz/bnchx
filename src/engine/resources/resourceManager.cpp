#include <engine/resources/resourceManager.h>
#include <cstdint>

namespace AirbotSimulator::Render {


void ResourceManager_t::init(std::vector<std::string> paths){
    textures.reserve(paths.size());
    for (const auto& path : paths) {
        loadTexture(path.c_str());
    }
    
}

void ResourceManager_t::loadTexture(const std::string& path){
    Image img = LoadImage(path.c_str());
    Texture2D texture = LoadTextureFromImage(img);
    UnloadImage(img);
    textures.push_back(texture);
}

Texture2D &ResourceManager_t::getTexture(uint32_t id){
    return textures.at(id);   
}


void ResourceManager_t::unload() {
    for (auto& texture : textures) {
        UnloadTexture(texture);
    }
    textures.clear();
}

}  // namespace AirbotSimulator::Render
