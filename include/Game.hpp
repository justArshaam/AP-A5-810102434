#ifndef GAME_HPP
#define GAME_HPP

#include "AssetManager.hpp"
#include "Chef.hpp"
#include "Map.hpp"

#include <SFML/Graphics.hpp>

class Game
{
public:
    Game();
    void run();

private:
    void processEvents();
    void handleInteract();
    void handleAction(float dt);
    void update(float dt);
    void render();

    sf::RenderWindow window_;
    AssetManager assets_;
    Map map_;
    Chef chef_;
};

#endif