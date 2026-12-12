#include "Game.hpp"
#include "Config.hpp"

#include <algorithm>
#include <optional>

namespace
{
    const sf::Color WINDOW_BG_COLOR(30, 30, 38);
    constexpr float MAX_FRAME_DT = 0.05f;
}

Game::Game()
    : window_(sf::VideoMode({Setting::WINDOW_WIDTH, Setting::WINDOW_HEIGHT}),
              Setting::WINDOW_TITLE)
{
    window_.setFramerateLimit(Setting::FPS_LIMIT);
    window_.setKeyRepeatEnabled(false);
    assets_.loadAllTextures();
    map_.loadFromFile(Setting::MAP_PATH);

    sf::Vector2i spawnCell = map_.findSpawnCell();
    chef_.spawnAt(map_.gridToWorldCenter(spawnCell.y, spawnCell.x));
}

void Game::run()
{
    sf::Clock clock;
    while (window_.isOpen())
    {
        float dt = std::min(clock.restart().asSeconds(), MAX_FRAME_DT);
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
            else if (keyPressed->code == sf::Keyboard::Key::Space)
            {
                handleInteract();
            }
        }
    }
}

void Game::handleInteract()
{
    sf::Vector2i targetCell = chef_.getTargetCell(map_);
    Station *station = map_.getStation(targetCell.y, targetCell.x);
    if (station)
    {
        station->onInteract(chef_.getHeldItem());
    }
}

void Game::handleAction(float dt)
{
    if (!sf::Keyboard::isKeyPressed(sf::Keyboard::Key::F))
    {
        return;
    }

    sf::Vector2i targetCell = chef_.getTargetCell(map_);
    Station *station = map_.getStation(targetCell.y, targetCell.x);
    if (station)
    {
        station->onAction(dt, chef_.getHeldItem());
    }
}

void Game::update(float dt)
{
    if (!window_.hasFocus())
    {
        return;
    }
    chef_.update(dt, map_);
    handleAction(dt);
    map_.update(dt);
}

void Game::render()
{
    window_.clear(WINDOW_BG_COLOR);
    map_.render(window_, assets_);

    sf::Vector2i targetCell = chef_.getTargetCell(map_);
    map_.renderTileHighlight(window_, targetCell.y, targetCell.x);

    chef_.render(window_, assets_, map_);
    map_.renderOverlays(window_);
    window_.display();
}