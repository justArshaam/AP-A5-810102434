#ifndef ASSET_MANAGER_HPP
#define ASSET_MANAGER_HPP

#include <SFML/Graphics.hpp>
#include <string>
#include <unordered_map>

class AssetManager
{
public:
    void loadAllTextures();
    void loadFont(const std::string &filePath);

    const sf::Texture &getTexture(const std::string &key) const;
    const sf::Font &getFont() const;

private:
    std::unordered_map<std::string, sf::Texture> textures_;
    sf::Font font_;
};

#endif