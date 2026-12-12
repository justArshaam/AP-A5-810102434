#ifndef ORDER_MANAGER_HPP
#define ORDER_MANAGER_HPP

#include "Config.hpp"

#include <random>
#include <string>
#include <vector>

enum class GameState
{
    Playing,
    Won,
    Lost
};

enum class OrderUrgency
{
    Green,
    Yellow,
    Red
};

struct ActiveOrder
{
    Setting::RecipeConfig recipe;
    float remainingTime = 0.0f;
    float totalTime = 0.0f;

    float getTimeRatio() const;
    OrderUrgency getUrgency() const;
};

struct DeliveryResult
{
    bool matched = false;
    bool speedBonus = false;
    std::string recipeName;
    int scoreDelta = 0;
    int satisfactionDelta = 0;
};

class OrderManager
{
public:
    OrderManager();

    void reset();
    void update(float dt);
    DeliveryResult submitDelivery(const std::vector<std::string> &deliveredItems);

    const std::vector<ActiveOrder> &getActiveOrders() const;
    int getScore() const;
    int getSatisfaction() const;
    float getShiftTimeRemaining() const;
    GameState getGameState() const;

private:
    void spawnRandomOrder();
    float rollSpawnInterval();
    void adjustSatisfaction(int delta);
    int findBestMatchingOrder(const std::vector<std::string> &deliveredItems) const;
    int findMostUrgentOrder() const;
    static bool matchesRecipe(const std::vector<std::string> &delivered,
                              const std::vector<std::string> &required);

    std::vector<ActiveOrder> orders_;
    std::mt19937 rng_;
    float spawnTimer_ = 0.0f;
    float shiftTimeRemaining_ = 0.0f;
    int score_ = 0;
    int satisfaction_ = 0;
    GameState state_ = GameState::Playing;
};

#endif