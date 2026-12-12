#include "ProcessingStations.hpp"
#include "Config.hpp"
#include <cmath>
#include <utility>

namespace
{
    constexpr float DIRTY_STACK_STEP_RATIO = 0.05f;
    constexpr int MAX_VISIBLE_DIRTY_PLATES = 3;
    constexpr float STATION_ITEM_SIZE_RATIO = 0.70f;
    constexpr float FIRE_GLOW_ALPHA_MIN = 70.0f;
    constexpr float FIRE_GLOW_ALPHA_RANGE = 75.0f;
    constexpr float FIRE_PULSE_SPEED = 12.0f;

    const sf::Color COLA_BAR_COLOR(145, 110, 195);
    const sf::Color ORANGE_BAR_COLOR(245, 150, 35);
    const sf::Color WASH_BAR_COLOR(75, 185, 245);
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

SodaMachineStation::SodaMachineStation(DrinkType drinkType)
    : drinkType_(drinkType)
{
}

void SodaMachineStation::onInteract(std::unique_ptr<Item> &)
{
}

void SodaMachineStation::onAction(float dt, std::unique_ptr<Item> &chefItem)
{
    auto *cup = dynamic_cast<Cup *>(chefItem.get());
    if (!cup || !cup->isEmpty())
    {
        return;
    }

    activeThisFrame_ = true;
    fillTimer_ += dt;
    if (fillTimer_ >= Setting::SODA_FILL_TIME)
    {
        cup->setDrink(drinkType_);
        fillTimer_ = 0.0f;
        activeThisFrame_ = false;
    }
}

void SodaMachineStation::update(float)
{
    if (!activeThisFrame_)
    {
        fillTimer_ = 0.0f;
    }
    activeThisFrame_ = false;
}

void SodaMachineStation::renderOverlay(sf::RenderWindow &window,
                                       sf::Vector2f center,
                                       float tileSize) const
{
    if (fillTimer_ > 0.0f)
    {
        sf::Color color = (drinkType_ == DrinkType::Orange) ? ORANGE_BAR_COLOR : COLA_BAR_COLOR;
        drawProgressBar(window, center, tileSize, fillTimer_ / Setting::SODA_FILL_TIME, color);
    }
}

void SinkStation::onInteract(std::unique_ptr<Item> &chefItem)
{
    if (auto *plate = dynamic_cast<Plate *>(chefItem.get()))
    {
        if (plate->getState() == PlateState::Dirty)
        {
            chefItem.reset();
            ++dirtyCount_;
        }
        return;
    }

    if (!chefItem && cleanCount_ > 0)
    {
        chefItem = std::make_unique<Plate>(PlateState::Clean);
        --cleanCount_;
    }
}

void SinkStation::onAction(float dt, std::unique_ptr<Item> &chefItem)
{
    if (dirtyCount_ > 0 && !chefItem)
    {
        washingInHand_ = false;
        activeThisFrame_ = true;
        washTimer_ += dt;
        if (washTimer_ >= Setting::WASH_TIME)
        {
            --dirtyCount_;
            ++cleanCount_;
            washTimer_ = 0.0f;
        }
        return;
    }

    if (dirtyCount_ == 0)
    {
        auto *plate = dynamic_cast<Plate *>(chefItem.get());
        if (plate && plate->getState() == PlateState::Dirty)
        {
            washingInHand_ = true;
            activeThisFrame_ = true;
            washTimer_ += dt;
            if (washTimer_ >= Setting::WASH_TIME)
            {
                plate->setState(PlateState::Clean);
                washTimer_ = 0.0f;
                washingInHand_ = false;
            }
        }
    }
}

void SinkStation::update(float)
{
    if (washingInHand_ && !activeThisFrame_)
    {
        washTimer_ = 0.0f;
        washingInHand_ = false;
    }
    activeThisFrame_ = false;
}

void SinkStation::render(sf::RenderWindow &window,
                         const AssetManager &assets,
                         sf::Vector2f center,
                         float tileSize) const
{
    if (dirtyCount_ > 0)
    {
        Plate preview(PlateState::Dirty);
        preview.render(window, assets, center, tileSize * STATION_ITEM_SIZE_RATIO);
    }
    else if (cleanCount_ > 0)
    {
        Plate preview(PlateState::Clean);
        preview.render(window, assets, center, tileSize * STATION_ITEM_SIZE_RATIO);
    }
}

void SinkStation::renderOverlay(sf::RenderWindow &window,
                                sf::Vector2f center,
                                float tileSize) const
{
    if (washTimer_ > 0.0f)
    {
        drawProgressBar(window, center, tileSize, washTimer_ / Setting::WASH_TIME, WASH_BAR_COLOR);
    }
}

DeliveryStation::DeliveryStation(DeliveryCallback onDelivery)
    : onDelivery_(std::move(onDelivery))
{
}

void DeliveryStation::onInteract(std::unique_ptr<Item> &chefItem)
{
    if (!chefItem)
    {
        if (dirtyPlateCount_ > 0)
        {
            chefItem = std::make_unique<Plate>(PlateState::Dirty);
            --dirtyPlateCount_;
        }
        return;
    }

    if (auto *plate = dynamic_cast<Plate *>(chefItem.get()))
    {
        if (plate->getState() == PlateState::Clean && !plate->isEmpty())
        {
            std::vector<std::string> deliveredItems = plate->getRecipeKeys();
            chefItem.reset();
            pendingDirtyTimers_.push_back(Setting::DIRTY_PLATE_RETURN_DELAY);
            if (onDelivery_)
            {
                onDelivery_(deliveredItems);
            }
        }
        return;
    }

    if (auto *cup = dynamic_cast<Cup *>(chefItem.get()))
    {
        if (!cup->isEmpty())
        {
            std::vector<std::string> deliveredItems = {cup->getTextureKey()};
            chefItem.reset();
            if (onDelivery_)
            {
                onDelivery_(deliveredItems);
            }
        }
    }
}

void DeliveryStation::update(float dt)
{
    for (auto it = pendingDirtyTimers_.begin(); it != pendingDirtyTimers_.end();)
    {
        *it -= dt;
        if (*it <= 0.0f)
        {
            ++dirtyPlateCount_;
            it = pendingDirtyTimers_.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

void DeliveryStation::render(sf::RenderWindow &window,
                             const AssetManager &assets,
                             sf::Vector2f center,
                             float tileSize) const
{
    int visibleCount = dirtyPlateCount_ < MAX_VISIBLE_DIRTY_PLATES
                           ? dirtyPlateCount_
                           : MAX_VISIBLE_DIRTY_PLATES;
    Plate preview(PlateState::Dirty);

    for (int i = 0; i < visibleCount; ++i)
    {
        sf::Vector2f pos{
            center.x,
            center.y - static_cast<float>(i) * (tileSize * DIRTY_STACK_STEP_RATIO)};
        preview.render(window, assets, pos, tileSize * STATION_ITEM_SIZE_RATIO);
    }
}

int DeliveryStation::getDirtyPlateCount() const
{
    return dirtyPlateCount_;
}