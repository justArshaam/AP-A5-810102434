#include "Station.hpp"

#include <algorithm>
#include <cmath>

namespace
{
    constexpr float STATION_ITEM_SIZE_RATIO = 0.70f;
    constexpr float PLATE_STACK_STEP_RATIO = 0.05f;
    constexpr int MAX_VISIBLE_STACK_PLATES = 3;

    constexpr float BAR_WIDTH_RATIO = 0.80f;
    constexpr float BAR_HEIGHT_RATIO = 0.14f;
    constexpr float BAR_Y_OFFSET_RATIO = 0.60f;
    constexpr float BAR_BORDER_THICKNESS = 1.5f;

    constexpr float WARNING_RADIUS_RATIO = 0.18f;
    constexpr float WARNING_Y_OFFSET_RATIO = 0.64f;
    constexpr float WARNING_PULSE_SPEED = 10.0f;

    const sf::Color BAR_BG_COLOR(25, 25, 32, 230);
    const sf::Color BAR_BORDER_COLOR(235, 235, 240, 220);
    const sf::Color WARNING_RED_COLOR(225, 45, 45);
    const sf::Color WARNING_ORANGE_COLOR(255, 140, 30);
    const sf::Color WARNING_MARK_COLOR(255, 255, 255);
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
void Station::renderOverlay(sf::RenderWindow &,
                            sf::Vector2f,
                            float) const
{
}

void Station::drawProgressBar(sf::RenderWindow &window,
                              sf::Vector2f stationCenter,
                              float tileSize,
                              float ratio,
                              sf::Color fillColor)
{
    float clamped = std::clamp(ratio, 0.0f, 1.0f);
    float width = tileSize * BAR_WIDTH_RATIO;
    float height = tileSize * BAR_HEIGHT_RATIO;
    float left = stationCenter.x - width * 0.5f;
    float top = stationCenter.y - tileSize * BAR_Y_OFFSET_RATIO;

    sf::RectangleShape background({width, height});
    background.setPosition({left, top});
    background.setFillColor(BAR_BG_COLOR);
    background.setOutlineColor(BAR_BORDER_COLOR);
    background.setOutlineThickness(BAR_BORDER_THICKNESS);
    window.draw(background);

    if (clamped > 0.0f)
    {
        sf::RectangleShape fill({width * clamped, height});
        fill.setPosition({left, top});
        fill.setFillColor(fillColor);
        window.draw(fill);
    }
}

void Station::drawWarningBadge(sf::RenderWindow &window,
                               sf::Vector2f stationCenter,
                               float tileSize,
                               float animTime)
{
    float radius = tileSize * WARNING_RADIUS_RATIO;
    sf::Vector2f center{stationCenter.x, stationCenter.y - tileSize * WARNING_Y_OFFSET_RATIO};
    bool pulse = std::sin(animTime * WARNING_PULSE_SPEED) >= 0.0f;

    sf::CircleShape badge(radius);
    badge.setOrigin({radius, radius});
    badge.setPosition(center);
    badge.setFillColor(pulse ? WARNING_RED_COLOR : WARNING_ORANGE_COLOR);
    badge.setOutlineColor(WARNING_MARK_COLOR);
    badge.setOutlineThickness(BAR_BORDER_THICKNESS);
    window.draw(badge);

    sf::RectangleShape bar({radius * 0.30f, radius * 0.85f});
    bar.setOrigin({radius * 0.15f, radius * 0.425f});
    bar.setPosition({center.x, center.y - radius * 0.22f});
    bar.setFillColor(WARNING_MARK_COLOR);
    window.draw(bar);

    sf::RectangleShape dot({radius * 0.30f, radius * 0.30f});
    dot.setOrigin({radius * 0.15f, radius * 0.15f});
    dot.setPosition({center.x, center.y + radius * 0.45f});
    dot.setFillColor(WARNING_MARK_COLOR);
    window.draw(dot);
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