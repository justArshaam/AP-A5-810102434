#ifndef CHEF_HPP
#define CHEF_HPP

#include "AssetManager.hpp"
#include "Map.hpp"

#include <SFML/Graphics.hpp>

enum class Direction
{
    Up,
    Right,
    Down,
    Left
};

class Chef
{
public:
    void spawnAt(sf::Vector2f worldPosition);
    void update(float dt, const Map &map);
    void render(sf::RenderWindow &window, const AssetManager &assets, const Map &map) const;

    sf::Vector2f getPosition() const;
    Direction getFacing() const;
    sf::Vector2i getTargetCell(const Map &map) const;

private:
    sf::Vector2f readMovementInput() const;
    void updateFacing(sf::Vector2f input);
    bool canOccupy(sf::Vector2f candidatePos, float halfHitbox, const Map &map) const;
    float directionToDegrees(Direction direction) const;

    sf::Vector2f position_{0.0f, 0.0f};
    Direction facing_ = Direction::Up;
};

#endif #ifndef CHEF_HPP
#define CHEF_HPP

#include "AssetManager.hpp"
#include "Map.hpp"

#include <SFML/Graphics.hpp>

enum class Direction
{
    Up,
    Right,
    Down,
    Left
};

class Chef
{
public:
    void spawnAt(sf::Vector2f worldPosition);
    void update(float dt, const Map &map);
    void render(sf::RenderWindow &window, const AssetManager &assets, const Map &map) const;

    sf::Vector2f getPosition() const;
    Direction getFacing() const;
    sf::Vector2i getTargetCell(const Map &map) const;

private:
    sf::Vector2f readMovementInput() const;
    void updateFacing(sf::Vector2f input);
    bool canOccupy(sf::Vector2f candidatePos, float halfHitbox, const Map &map) const;
    float directionToDegrees(Direction direction) const;

    sf::Vector2f position_{0.0f, 0.0f};
    Direction facing_ = Direction::Up;
};

#endif