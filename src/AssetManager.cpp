#include "AssetManager.hpp"
#include "Config.hpp"

#include <stdexcept>
#include <utility>

void AssetManager::loadAllTextures()
{
    for (const auto &[key, path] : Setting::TEXTURE_PATHS)
    {
        sf::Texture texture;
        if (!texture.loadFromFile(path))
        {
            throw std::runtime_error("Failed to load texture: " + path);
        }
        texture.setSmooth(false);
        textures_.emplace(key, std::move(texture));
    }
}

void AssetManager::loadFont(const std::string &filePath)
{
    if (!font_.openFromFile(filePath))
    {
        throw std::runtime_error("Failed to load font: " + filePath);
    }
}

const sf::Texture &AssetManager::getTexture(const std::string &key) const
{
    auto it = textures_.find(key);
    if (it == textures_.end())
    {
        throw std::runtime_error("Texture key not found: " + key);
    }
    return it->second;
}

const sf::Font &AssetManager::getFont() const
{
    return font_;
}