#ifndef PROCESSING_STATIONS_HPP
#define PROCESSING_STATIONS_HPP

#include "Station.hpp"

class CuttingBoardStation : public Station
{
public:
    void onInteract(std::unique_ptr<Item> &chefItem) override;
    void onAction(float dt, std::unique_ptr<Item> &chefItem) override;
    void render(sf::RenderWindow &window,
                const AssetManager &assets,
                sf::Vector2f center,
                float tileSize) const override;
    void renderOverlay(sf::RenderWindow &window,
                       sf::Vector2f center,
                       float tileSize) const override;

private:
    static bool isChoppable(const Ingredient &ingredient);

    std::unique_ptr<Ingredient> item_;
    float chopTimer_ = 0.0f;
};

class GrillStation : public Station
{
public:
    void onInteract(std::unique_ptr<Item> &chefItem) override;
    void update(float dt) override;
    void render(sf::RenderWindow &window,
                const AssetManager &assets,
                sf::Vector2f center,
                float tileSize) const override;
    void renderOverlay(sf::RenderWindow &window,
                       sf::Vector2f center,
                       float tileSize) const override;

private:
    void resetTimers();

    std::unique_ptr<Ingredient> meat_;
    float cookTimer_ = 0.0f;
    float burnTimer_ = 0.0f;
    float fireAnimTime_ = 0.0f;
};

class SodaMachineStation : public Station
{
public:
    explicit SodaMachineStation(DrinkType drinkType);

    void onInteract(std::unique_ptr<Item> &chefItem) override;
    void onAction(float dt, std::unique_ptr<Item> &chefItem) override;
    void update(float dt) override;
    void renderOverlay(sf::RenderWindow &window,
                       sf::Vector2f center,
                       float tileSize) const override;

private:
    DrinkType drinkType_;
    float fillTimer_ = 0.0f;
    bool activeThisFrame_ = false;
};

class SinkStation : public Station
{
public:
    void onInteract(std::unique_ptr<Item> &chefItem) override;
    void onAction(float dt, std::unique_ptr<Item> &chefItem) override;
    void update(float dt) override;
    void render(sf::RenderWindow &window,
                const AssetManager &assets,
                sf::Vector2f center,
                float tileSize) const override;
    void renderOverlay(sf::RenderWindow &window,
                       sf::Vector2f center,
                       float tileSize) const override;

private:
    int dirtyCount_ = 0;
    int cleanCount_ = 0;
    float washTimer_ = 0.0f;
    bool washingInHand_ = false;
    bool activeThisFrame_ = false;
};

class DeliveryStation : public Station
{
public:
    explicit DeliveryStation(DeliveryCallback onDelivery);

    void onInteract(std::unique_ptr<Item> &chefItem) override;
    void update(float dt) override;
    void render(sf::RenderWindow &window,
                const AssetManager &assets,
                sf::Vector2f center,
                float tileSize) const override;

    int getDirtyPlateCount() const;

private:
    DeliveryCallback onDelivery_;
    std::vector<float> pendingDirtyTimers_;
    int dirtyPlateCount_ = 0;
};

#endif