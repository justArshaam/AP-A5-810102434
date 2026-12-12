#include "OrderManager.hpp"

#include <algorithm>
#include <cstddef>

namespace
{
    constexpr int INITIAL_ORDER_COUNT = 2;
    constexpr float EMPTY_QUEUE_RESPAWN_CAP = 1.5f;
}

float ActiveOrder::getTimeRatio() const
{
    if (totalTime <= 0.0f)
    {
        return 0.0f;
    }
    return std::clamp(remainingTime / totalTime, 0.0f, 1.0f);
}

OrderUrgency ActiveOrder::getUrgency() const
{
    float ratio = getTimeRatio();
    if (ratio > Setting::ORDER_GREEN_THRESHOLD)
    {
        return OrderUrgency::Green;
    }
    if (ratio >= Setting::ORDER_YELLOW_THRESHOLD)
    {
        return OrderUrgency::Yellow;
    }
    return OrderUrgency::Red;
}

OrderManager::OrderManager()
    : rng_(std::random_device{}())
{
    reset();
}

void OrderManager::reset()
{
    orders_.clear();
    shiftTimeRemaining_ = Setting::SHIFT_DURATION_SEC;
    score_ = 0;
    satisfaction_ = Setting::INITIAL_SATISFACTION;
    state_ = GameState::Playing;

    int initialCount = std::min(INITIAL_ORDER_COUNT, Setting::MAX_ACTIVE_ORDERS);
    for (int i = 0; i < initialCount; ++i)
    {
        spawnRandomOrder();
    }
    spawnTimer_ = rollSpawnInterval();
}

void OrderManager::update(float dt)
{
    if (state_ != GameState::Playing)
    {
        return;
    }

    shiftTimeRemaining_ -= dt;

    for (auto it = orders_.begin(); it != orders_.end();)
    {
        it->remainingTime -= dt;
        if (it->remainingTime <= 0.0f)
        {
            it = orders_.erase(it);
            adjustSatisfaction(-Setting::EXPIRED_SATISFACTION_LOSS);
        }
        else
        {
            ++it;
        }
    }

    if (satisfaction_ <= Setting::MIN_SATISFACTION)
    {
        state_ = GameState::Lost;
        return;
    }

    if (shiftTimeRemaining_ <= 0.0f)
    {
        shiftTimeRemaining_ = 0.0f;
        state_ = GameState::Won;
        return;
    }

    if (static_cast<int>(orders_.size()) < Setting::MAX_ACTIVE_ORDERS)
    {
        if (orders_.empty() && spawnTimer_ > EMPTY_QUEUE_RESPAWN_CAP)
        {
            spawnTimer_ = EMPTY_QUEUE_RESPAWN_CAP;
        }
        spawnTimer_ -= dt;
        if (spawnTimer_ <= 0.0f)
        {
            spawnRandomOrder();
            spawnTimer_ = rollSpawnInterval();
        }
    }
}

DeliveryResult OrderManager::submitDelivery(const std::vector<std::string> &deliveredItems)
{
    DeliveryResult result;
    if (state_ != GameState::Playing)
    {
        return result;
    }

    int matchIndex = findBestMatchingOrder(deliveredItems);
    if (matchIndex != -1)
    {
        ActiveOrder matchedOrder = orders_[matchIndex];
        bool hasSpeedBonus = matchedOrder.getTimeRatio() > Setting::ORDER_GREEN_THRESHOLD;
        orders_.erase(orders_.begin() + matchIndex);

        int scoreGain = matchedOrder.recipe.base_score +
                        (hasSpeedBonus ? Setting::SPEED_BONUS_SCORE : 0);
        int satGain = Setting::DELIVERY_SATISFACTION_GAIN +
                      (hasSpeedBonus ? Setting::SPEED_SATISFACTION_BONUS : 0);

        score_ += scoreGain;
        adjustSatisfaction(satGain);

        result.matched = true;
        result.speedBonus = hasSpeedBonus;
        result.recipeName = matchedOrder.recipe.name;
        result.scoreDelta = scoreGain;
        result.satisfactionDelta = satGain;
        return result;
    }

    int urgentIndex = findMostUrgentOrder();
    if (urgentIndex != -1)
    {
        result.recipeName = orders_[urgentIndex].recipe.name;
        orders_.erase(orders_.begin() + urgentIndex);
    }

    int prevScore = score_;
    score_ = std::max(0, score_ - Setting::WRONG_DELIVERY_PENALTY);
    adjustSatisfaction(-Setting::WRONG_SATISFACTION_LOSS);

    if (satisfaction_ <= Setting::MIN_SATISFACTION)
    {
        state_ = GameState::Lost;
    }

    result.matched = false;
    result.scoreDelta = score_ - prevScore;
    result.satisfactionDelta = -Setting::WRONG_SATISFACTION_LOSS;
    return result;
}

const std::vector<ActiveOrder> &OrderManager::getActiveOrders() const
{
    return orders_;
}

int OrderManager::getScore() const
{
    return score_;
}

int OrderManager::getSatisfaction() const
{
    return satisfaction_;
}

float OrderManager::getShiftTimeRemaining() const
{
    return shiftTimeRemaining_;
}

GameState OrderManager::getGameState() const
{
    return state_;
}

void OrderManager::spawnRandomOrder()
{
    if (Setting::RECIPES.empty())
    {
        return;
    }
    std::uniform_int_distribution<std::size_t> dist(0, Setting::RECIPES.size() - 1);
    const Setting::RecipeConfig &recipe = Setting::RECIPES[dist(rng_)];
    orders_.push_back({recipe, recipe.time_limit, recipe.time_limit});
}

float OrderManager::rollSpawnInterval()
{
    std::uniform_real_distribution<float> dist(Setting::ORDER_SPAWN_INTERVAL_MIN,
                                               Setting::ORDER_SPAWN_INTERVAL_MAX);
    return dist(rng_);
}

void OrderManager::adjustSatisfaction(int delta)
{
    satisfaction_ = std::clamp(satisfaction_ + delta,
                               Setting::MIN_SATISFACTION,
                               Setting::MAX_SATISFACTION);
}

int OrderManager::findBestMatchingOrder(const std::vector<std::string> &deliveredItems) const
{
    int bestIndex = -1;
    for (int i = 0; i < static_cast<int>(orders_.size()); ++i)
    {
        if (!matchesRecipe(deliveredItems, orders_[i].recipe.required_items))
        {
            continue;
        }
        if (bestIndex == -1 || orders_[i].remainingTime < orders_[bestIndex].remainingTime)
        {
            bestIndex = i;
        }
    }
    return bestIndex;
}

int OrderManager::findMostUrgentOrder() const
{
    int bestIndex = -1;
    for (int i = 0; i < static_cast<int>(orders_.size()); ++i)
    {
        if (bestIndex == -1 || orders_[i].remainingTime < orders_[bestIndex].remainingTime)
        {
            bestIndex = i;
        }
    }
    return bestIndex;
}

bool OrderManager::matchesRecipe(const std::vector<std::string> &delivered,
                                 const std::vector<std::string> &required)
{
    if (delivered.size() != required.size())
    {
        return false;
    }
    std::vector<std::string> sortedDelivered = delivered;
    std::vector<std::string> sortedRequired = required;
    std::sort(sortedDelivered.begin(), sortedDelivered.end());
    std::sort(sortedRequired.begin(), sortedRequired.end());
    return sortedDelivered == sortedRequired;
}