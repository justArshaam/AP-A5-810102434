#include "Chef.hpp"
#include "Config.hpp"

#include <cmath>

namespace
{
    constexpr float HITBOX_HALF_RATIO = 0.40f;
    constexpr float ANGLE_UP = 0.0f;
    constexpr float ANGLE_RIGHT = 90.0f;
    constexpr float ANGLE_DOWN = 180.0f;
    constexpr float ANGLE_LEFT = 270.0f;
}

void Chef::spawnAt(sf::Vector2f worldPosition)
{
    position_ = worldPosition;
    facing_ = Direction::Up;
}

void Chef::update(float dt, const Map &map)
{
    sf::Vector2f input = readMovementInput();
    if (input.x == 0.0f && input.y == 0.0f)
    {
        return;
    }

    updateFacing(input);

    float length = std::hypot(input.x, input.y);
    sf::Vector2f normalized{input.x / length, input.y / length};
    float scale = static_cast<float>(map.getTileSize()) / static_cast<float>(Setting::TILE_SIZE);
    float step = Setting::CHEF_SPEED * scale * dt;
    float halfHitbox = (Setting::CHEF_SIZE * scale) * HITBOX_HALF_RATIO;

    sf::Vector2f nextX{position_.x + normalized.x * step, position_.y};
    if (canOccupy(nextX, halfHitbox, map))
    {
        position_.x = nextX.x;
    }

    sf::Vector2f nextY{position_.x, position_.y + normalized.y * step};
    if (canOccupy(nextY, halfHitbox, map))
    {
        position_.y = nextY.y;
    }
}

void Chef::render(sf::RenderWindow &window, const AssetManager &assets, const Map &map) const
{
    const sf::Texture &texture = assets.getTexture("chef");
    sf::Sprite sprite(texture);
    sf::Vector2u texSize = texture.getSize();

    float scale = static_cast<float>(map.getTileSize()) / static_cast<float>(Setting::TILE_SIZE);
    float targetSize = Setting::CHEF_SIZE * scale;

    sprite.setOrigin({static_cast<float>(texSize.x) * 0.5f,
                      static_cast<float>(texSize.y) * 0.5f});
    sprite.setScale({targetSize / static_cast<float>(texSize.x),
                     targetSize / static_cast<float>(texSize.y)});
    sprite.setPosition(position_);
    sprite.setRotation(sf::degrees(directionToDegrees(facing_)));
    window.draw(sprite);
}

sf::Vector2f Chef::getPosition() const
{
    return position_;
}

Direction Chef::getFacing() const
{
    return facing_;
}

sf::Vector2i Chef::getTargetCell(const Map &map) const
{
    sf::Vector2i current = map.worldToGrid(position_);
    switch (facing_)
    {
    case Direction::Up:
        return {current.x, current.y - 1};
    case Direction::Right:
        return {current.x + 1, current.y};
    case Direction::Down:
        return {current.x, current.y + 1};
    case Direction::Left:
        return {current.x - 1, current.y};
    }
    return current;
}

sf::Vector2f Chef::readMovementInput() const
{
    sf::Vector2f direction{0.0f, 0.0f};
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
        direction.y -= 1.0f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
        direction.y += 1.0f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        direction.x -= 1.0f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        direction.x += 1.0f;
    return direction;
}

void Chef::updateFacing(sf::Vector2f input)
{
    if (input.y == 0.0f)
    {
        facing_ = (input.x > 0.0f) ? Direction::Right : Direction::Left;
        return;
    }
    if (input.x == 0.0f)
    {
        facing_ = (input.y > 0.0f) ? Direction::Down : Direction::Up;
        return;
    }

    bool keepsHorizontal = (facing_ == Direction::Right && input.x > 0.0f) ||
                           (facing_ == Direction::Left && input.x < 0.0f);
    bool keepsVertical = (facing_ == Direction::Down && input.y > 0.0f) ||
                         (facing_ == Direction::Up && input.y < 0.0f);
    if (!keepsHorizontal && !keepsVertical)
    {
        facing_ = (input.x > 0.0f) ? Direction::Right : Direction::Left;
    }
}

bool Chef::canOccupy(sf::Vector2f candidatePos, float halfHitbox, const Map &map) const
{
    const sf::Vector2f corners[4] = {
        {candidatePos.x - halfHitbox, candidatePos.y - halfHitbox},
        {candidatePos.x + halfHitbox, candidatePos.y - halfHitbox},
        {candidatePos.x - halfHitbox, candidatePos.y + halfHitbox},
        {candidatePos.x + halfHitbox, candidatePos.y + halfHitbox}};

    for (const auto &corner : corners)
    {
        sf::Vector2i cell = map.worldToGrid(corner);
        if (!map.isWalkable(cell.y, cell.x))
        {
            return false;
        }
    }
    return true;
}

float Chef::directionToDegrees(Direction direction) const
{
    switch (direction)
    {
    case Direction::Up:
        return ANGLE_UP;
    case Direction::Right:
        return ANGLE_RIGHT;
    case Direction::Down:
        return ANGLE_DOWN;
    case Direction::Left:
        return ANGLE_LEFT;
    }
    return ANGLE_UP;
}