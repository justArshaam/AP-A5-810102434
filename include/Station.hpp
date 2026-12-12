#ifndef STATION_HPP
#define STATION_HPP

#include "AssetManager.hpp"
#include "Item.hpp"

#include <SFML/Graphics.hpp>
#include <memory>
#include <functional>
#include <string>
#include <vector>

using DeliveryCallback = std::function<void(const std::vector<std::string> &)>;

class Station
{
public:
    virtual ~Station() = default;

    virtual void onInteract(std::unique_ptr<Item> &chefItem) = 0;
    virtual void onAction(float dt, std::unique_ptr<Item> &chefItem);
    virtual void update(float dt);
    virtual void render(sf::RenderWindow &window,
                        const AssetManager &assets,
                        sf::Vector2f center,
                        float tileSize) const;
    virtual void renderOverlay(sf::RenderWindow &window,
                               sf::Vector2f center,
                               float tileSize) const;

protected:
    static void drawProgressBar(sf::RenderWindow &window,
                                sf::Vector2f stationCenter,
                                float tileSize,
                                float ratio,
                                sf::Color fillColor);
    static void drawWarningBadge(sf::RenderWindow &window,
                                 sf::Vector2f stationCenter,
                                 float tileSize,
                                 float animTime);
};
class TableStation : public Station
{
public:
    void onInteract(std::unique_ptr<Item> &chefItem) override;
    void render(sf::RenderWindow &window,
                const AssetManager &assets,
                sf::Vector2f center,
                float tileSize) const override;

private:
    bool tryCombine(std::unique_ptr<Item> &chefItem);

    std::unique_ptr<Item> item_;
};

class DispenserStation : public Station
{
public:
    explicit DispenserStation(IngredientType type);
    void onInteract(std::unique_ptr<Item> &chefItem) override;

private:
    IngredientType type_;
};

class PlateStation : public Station
{
public:
    explicit PlateStation(int initialCount);

    void onInteract(std::unique_ptr<Item> &chefItem) override;
    void render(sf::RenderWindow &window,
                const AssetManager &assets,
                sf::Vector2f center,
                float tileSize) const override;

    int getPlateCount() const;

private:
    int plateCount_;
};

class CupStation : public Station
{
public:
    void onInteract(std::unique_ptr<Item> &chefItem) override;
};

class TrashStation : public Station
{
public:
    void onInteract(std::unique_ptr<Item> &chefItem) override;
};

#endif