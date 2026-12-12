#include "ProcessingStations.hpp"
#include "Config.hpp"

namespace
{
    constexpr float STATION_ITEM_SIZE_RATIO = 0.70f;
    const sf::Color CHOP_BAR_COLOR(80, 210, 95);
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