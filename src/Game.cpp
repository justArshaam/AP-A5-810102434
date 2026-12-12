#include "Game.hpp"
#include "Config.hpp"

#include <optional>

namespace
{
    const sf::Color WINDOW_BG_COLOR(30, 30, 38);
}

Game::Game()
    : window_(sf::VideoMode({Setting::WINDOW_WIDTH, Setting::WINDOW_HEIGHT}),
              Setting::WINDOW_TITLE)
{
    window_.setFramerateLimit(Setting::FPS_LIMIT);
    assets_.loadAllTextures();
    map_.loadFromFile(Setting::MAP_PATH);
}

void Game::run()
{
    sf::Clock clock;
    while (window_.isOpen())
    {
        float dt = clock.restart().asSeconds();
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents()
{
    while (const std::optional event = window_.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window_.close();
        }
        else if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
            if (keyPressed->code == sf::Keyboard::Key::Escape)
            {
                window_.close();
            }
        }
    }
}

void Game::update(float)
{
}

void Game::render()
{
    window_.clear(WINDOW_BG_COLOR);
    map_.render(window_, assets_);
    window_.display();
}