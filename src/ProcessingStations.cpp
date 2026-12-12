#include "ProcessingStations.hpp"
#include "Config.hpp"
#include <cmath>

namespace
{
    constexpr float STATION_ITEM_SIZE_RATIO = 0.70f;
    constexpr float FIRE_GLOW_ALPHA_MIN = 70.0f;
    constexpr float FIRE_GLOW_ALPHA_RANGE = 75.0f;
    constexpr float FIRE_PULSE_SPEED = 12.0f;

    const sf::Color CHOP_BAR_COLOR(80, 210, 95);
    const sf::Color COOK_BAR_COLOR(70, 215, 95);
    const sf::Color BURN_BAR_COLOR(235, 55, 45);
}

bool CuttingBoardStation::isChoppable(const Ingredient &ingredient)
{
    bool isVeggie = ingredient.getType() == IngredientType::Lettuce ||
                    ingredient.getType() == IngredientType::Tomato;
    return isVeggie && ingredient.getState() == IngredientState::Raw;
}

void CuttingBoardStation::onInteract(std::unique_ptr<Item> &chefItem)
{
    if (!item_ && chefItem)
    {
        auto *ingredient = dynamic_cast<Ingredient *>(chefItem.get());
        if (ingredient && isChoppable(*ingredient))
        {
            item_.reset(static_cast<Ingredient *>(chefItem.release()));
            chopTimer_ = 0.0f;
        }
        return;
    }

    if (item_ && !chefItem)
    {
        chefItem = std::move(item_);
        chopTimer_ = 0.0f;
        return;
    }

    if (item_ && chefItem)
    {
        if (auto *plate = dynamic_cast<Plate *>(chefItem.get()))
        {
            if (plate->addIngredient(*item_))
            {
                item_.reset();
                chopTimer_ = 0.0f;
            }
        }
    }
}

void CuttingBoardStation::onAction(float dt, std::unique_ptr<Item> &chefItem)
{
    if (!item_ || chefItem || item_->getState() != IngredientState::Raw)
    {
        return;
    }

    chopTimer_ += dt;
    if (chopTimer_ >= Setting::CHOP_TIME)
    {
        item_->setState(IngredientState::Chopped);
        chopTimer_ = 0.0f;
    }
}

void CuttingBoardStation::render(sf::RenderWindow &window,
                                 const AssetManager &assets,
                                 sf::Vector2f center,
                                 float tileSize) const
{
    if (item_)
    {
        item_->render(window, assets, center, tileSize * STATION_ITEM_SIZE_RATIO);
    }
}

void CuttingBoardStation::renderOverlay(sf::RenderWindow &window,
                                        sf::Vector2f center,
                                        float tileSize) const
{
    if (item_ && item_->getState() == IngredientState::Raw && chopTimer_ > 0.0f)
    {
        drawProgressBar(window, center, tileSize, chopTimer_ / Setting::CHOP_TIME, CHOP_BAR_COLOR);
    }
}

void GrillStation::resetTimers()
{
    cookTimer_ = 0.0f;
    burnTimer_ = 0.0f;
    fireAnimTime_ = 0.0f;
}

void GrillStation::onInteract(std::unique_ptr<Item> &chefItem)
{
    if (!meat_ && chefItem)
    {
        auto *ingredient = dynamic_cast<Ingredient *>(chefItem.get());
        if (ingredient &&
            ingredient->getType() == IngredientType::Meat &&
            ingredient->getState() == IngredientState::Raw)
        {
            meat_.reset(static_cast<Ingredient *>(chefItem.release()));
            resetTimers();
        }
        return;
    }

    if (meat_ && chefItem)
    {
        if (auto *plate = dynamic_cast<Plate *>(chefItem.get()))
        {
            if (plate->addIngredient(*meat_))
            {
                meat_.reset();
                resetTimers();
            }
        }
        return;
    }

    if (meat_ && !chefItem)
    {
        if (meat_->getState() == IngredientState::Cooked ||
            meat_->getState() == IngredientState::Burnt)
        {
            chefItem = std::move(meat_);
            resetTimers();
        }
    }
}

void GrillStation::update(float dt)
{
    if (!meat_)
    {
        return;
    }

    if (meat_->getState() == IngredientState::Raw)
    {
        cookTimer_ += dt;
        if (cookTimer_ >= Setting::COOK_TIME)
        {
            meat_->setState(IngredientState::Cooked);
            burnTimer_ = 0.0f;
        }
    }
    else if (meat_->getState() == IngredientState::Cooked)
    {
        burnTimer_ += dt;
        if (burnTimer_ >= Setting::BURN_TIME)
        {
            meat_->setState(IngredientState::Burnt);
            fireAnimTime_ = 0.0f;
        }
    }
    else if (meat_->getState() == IngredientState::Burnt)
    {
        fireAnimTime_ += dt;
    }
}

void GrillStation::render(sf::RenderWindow &window,
                          const AssetManager &assets,
                          sf::Vector2f center,
                          float tileSize) const
{
    if (!meat_)
    {
        return;
    }

    if (meat_->getState() == IngredientState::Burnt)
    {
        float wave = 0.5f * (std::sin(fireAnimTime_ * FIRE_PULSE_SPEED) + 1.0f);
        auto alpha = static_cast<std::uint8_t>(FIRE_GLOW_ALPHA_MIN + wave * FIRE_GLOW_ALPHA_RANGE);
        sf::RectangleShape fireTint({tileSize, tileSize});
        fireTint.setOrigin({tileSize * 0.5f, tileSize * 0.5f});
        fireTint.setPosition(center);
        fireTint.setFillColor(sf::Color(255, 80, 20, alpha));
        window.draw(fireTint);
    }

    meat_->render(window, assets, center, tileSize * STATION_ITEM_SIZE_RATIO);
}

void GrillStation::renderOverlay(sf::RenderWindow &window,
                                 sf::Vector2f center,
                                 float tileSize) const
{
    if (!meat_)
    {
        return;
    }

    if (meat_->getState() == IngredientState::Raw)
    {
        drawProgressBar(window, center, tileSize, cookTimer_ / Setting::COOK_TIME, COOK_BAR_COLOR);
    }
    else if (meat_->getState() == IngredientState::Cooked)
    {
        drawProgressBar(window, center, tileSize, burnTimer_ / Setting::BURN_TIME, BURN_BAR_COLOR);
    }
    else if (meat_->getState() == IngredientState::Burnt)
    {
        drawWarningBadge(window, center, tileSize, fireAnimTime_);
    }
}