#include "Station.hpp"

namespace
{
    constexpr float STATION_ITEM_SIZE_RATIO = 0.70f;
    constexpr float PLATE_STACK_STEP_RATIO = 0.05f;
    constexpr int MAX_VISIBLE_STACK_PLATES = 3;
}

void Station::onAction(float, std::unique_ptr<Item> &)
{
}

void Station::update(float)
{
}

void Station::render(sf::RenderWindow &,
                     const AssetManager &,
                     sf::Vector2f,
                     float) const
{
}

void TableStation::onInteract(std::unique_ptr<Item> &chefItem)
{
    if (!chefItem && item_)
    {
        chefItem = std::move(item_);
        return;
    }
    if (chefItem && !item_)
    {
        item_ = std::move(chefItem);
        return;
    }
    if (chefItem && item_)
    {
        tryCombine(chefItem);
    }
}

bool TableStation::tryCombine(std::unique_ptr<Item> &chefItem)
{
    if (auto *tablePlate = dynamic_cast<Plate *>(item_.get()))
    {
        if (auto *chefIngredient = dynamic_cast<Ingredient *>(chefItem.get()))
        {
            if (tablePlate->addIngredient(*chefIngredient))
            {
                chefItem.reset();
                return true;
            }
        }
    }

    if (auto *chefPlate = dynamic_cast<Plate *>(chefItem.get()))
    {
        if (auto *tableIngredient = dynamic_cast<Ingredient *>(item_.get()))
        {
            if (chefPlate->addIngredient(*tableIngredient))
            {
                item_.reset();
                return true;
            }
        }
    }

    return false;
}

void TableStation::render(sf::RenderWindow &window,
                          const AssetManager &assets,
                          sf::Vector2f center,
                          float tileSize) const
{
    if (item_)
    {
        item_->render(window, assets, center, tileSize * STATION_ITEM_SIZE_RATIO);
    }
}

DispenserStation::DispenserStation(IngredientType type)
    : type_(type)
{
}

void DispenserStation::onInteract(std::unique_ptr<Item> &chefItem)
{
    if (!chefItem)
    {
        chefItem = std::make_unique<Ingredient>(type_);
    }
}

PlateStation::PlateStation(int initialCount)
    : plateCount_(initialCount)
{
}

void PlateStation::onInteract(std::unique_ptr<Item> &chefItem)
{
    if (!chefItem && plateCount_ > 0)
    {
        chefItem = std::make_unique<Plate>(PlateState::Clean);
        --plateCount_;
        return;
    }

    if (auto *plate = dynamic_cast<Plate *>(chefItem.get()))
    {
        if (plate->getState() == PlateState::Clean && plate->isEmpty())
        {
            chefItem.reset();
            ++plateCount_;
        }
    }
}

void PlateStation::render(sf::RenderWindow &window,
                          const AssetManager &assets,
                          sf::Vector2f center,
                          float tileSize) const
{
    int visibleCount = plateCount_ < MAX_VISIBLE_STACK_PLATES ? plateCount_ : MAX_VISIBLE_STACK_PLATES;
    Plate previewPlate(PlateState::Clean);

    for (int i = 0; i < visibleCount; ++i)
    {
        sf::Vector2f pos{
            center.x,
            center.y - static_cast<float>(i) * (tileSize * PLATE_STACK_STEP_RATIO)};
        previewPlate.render(window, assets, pos, tileSize * STATION_ITEM_SIZE_RATIO);
    }
}

int PlateStation::getPlateCount() const
{
    return plateCount_;
}

void CupStation::onInteract(std::unique_ptr<Item> &chefItem)
{
    if (!chefItem)
    {
        chefItem = std::make_unique<Cup>(DrinkType::Empty);
    }
}

void TrashStation::onInteract(std::unique_ptr<Item> &chefItem)
{
    if (!chefItem)
    {
        return;
    }

    if (dynamic_cast<Ingredient *>(chefItem.get()))
    {
        chefItem.reset();
        return;
    }

    if (auto *plate = dynamic_cast<Plate *>(chefItem.get()))
    {
        if (plate->getState() == PlateState::Clean && !plate->isEmpty())
        {
            plate->clearIngredients();
        }
        return;
    }

    if (auto *cup = dynamic_cast<Cup *>(chefItem.get()))
    {
        if (!cup->isEmpty())
        {
            chefItem.reset();
        }
    }
}