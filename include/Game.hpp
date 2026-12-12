#ifndef GAME_HPP
#define GAME_HPP

#include "AssetManager.hpp"
#include "Chef.hpp"
#include "Map.hpp"
#include "OrderManager.hpp"

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class Game
{
public:
    Game();
    void run();

private:
    void processEvents();
    void handleInteract();
    void handleAction(float dt);
    void handleDelivery(const std::vector<std::string> &deliveredItems);
    void update(float dt);
    void updateWindowTitle();
    void render();

    sf::RenderWindow window_;
    AssetManager assets_;
    Map map_;
    Chef chef_;
    OrderManager orderManager_;
};

#endif