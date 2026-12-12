#include "Item.hpp"

#include <algorithm>

namespace
{
    constexpr float BURGER_ON_PLATE_SCALE = 0.78f;
    constexpr float LAYER_SCALE = 0.65f;
    constexpr float SALAD_OFFSET_RATIO = 0.10f;
    constexpr float BUN_TOP_OFFSET_RATIO = -0.10f;
}

void Item::drawCenteredSprite(sf::RenderWindow &window,
                              const sf::Texture &texture,
                              sf::Vector2f center,
                              float size)
{
    sf::Sprite sprite(texture);
    sf::Vector2u texSize = texture.getSize();
    sprite.setOrigin({static_cast<float>(texSize.x) * 0.5f,
                      static_cast<float>(texSize.y) * 0.5f});
    sprite.setScale({size / static_cast<float>(texSize.x),
                     size / static_cast<float>(texSize.y)});
    sprite.setPosition(center);
    window.draw(sprite);
}

Ingredient::Ingredient(IngredientType type)
    : type_(type),
      state_(type == IngredientType::Bun ? IngredientState::Ready : IngredientState::Raw)
{
}

IngredientType Ingredient::getType() const
{
    return type_;
}

IngredientState Ingredient::getState() const
{
    return state_;
}

void Ingredient::setState(IngredientState state)
{
    state_ = state;
}

bool Ingredient::isReadyForPlate() const
{
    switch (type_)
    {
    case IngredientType::Bun:
        return state_ == IngredientState::Ready;
    case IngredientType::Meat:
        return state_ == IngredientState::Cooked;
    case IngredientType::Lettuce:
    case IngredientType::Tomato:
        return state_ == IngredientState::Chopped;
    }
    return false;
}

std::string Ingredient::getTextureKey() const
{
    switch (type_)
    {
    case IngredientType::Bun:
        return "bun";
    case IngredientType::Meat:
        if (state_ == IngredientState::Cooked)
            return "meat_cooked";
        if (state_ == IngredientState::Burnt)
            return "meat_burnt";
        return "meat_raw";
    case IngredientType::Lettuce:
        return state_ == IngredientState::Chopped ? "lettuce_chopped" : "lettuce_raw";
    case IngredientType::Tomato:
        return state_ == IngredientState::Chopped ? "tomato_chopped" : "tomato_raw";
    }
    return "bun";
}

void Ingredient::render(sf::RenderWindow &window,
                        const AssetManager &assets,
                        sf::Vector2f center,
                        float size) const
{
    drawCenteredSprite(window, assets.getTexture(getTextureKey()), center, size);
}

Plate::Plate(PlateState state)
    : state_(state)
{
}

PlateState Plate::getState() const
{
    return state_;
}

void Plate::setState(PlateState state)
{
    state_ = state;
    if (state_ == PlateState::Dirty)
    {
        ingredients_.clear();
    }
}

bool Plate::isEmpty() const
{
    return ingredients_.empty();
}

bool Plate::hasIngredient(IngredientType type) const
{
    return std::find(ingredients_.begin(), ingredients_.end(), type) != ingredients_.end();
}

bool Plate::canAddIngredient(const Ingredient &ingredient) const
{
    if (state_ != PlateState::Clean)
    {
        return false;
    }
    if (!ingredient.isReadyForPlate())
    {
        return false;
    }
    return !hasIngredient(ingredient.getType());
}

bool Plate::addIngredient(const Ingredient &ingredient)
{
    if (!canAddIngredient(ingredient))
    {
        return false;
    }
    ingredients_.push_back(ingredient.getType());
    return true;
}

void Plate::clearIngredients()
{
    ingredients_.clear();
}

std::vector<std::string> Plate::getRecipeKeys() const
{
    std::vector<std::string> keys;
    keys.reserve(ingredients_.size());
    for (IngredientType type : ingredients_)
    {
        switch (type)
        {
        case IngredientType::Bun:
            keys.push_back("bun");
            break;
        case IngredientType::Meat:
            keys.push_back("meat_cooked");
            break;
        case IngredientType::Lettuce:
            keys.push_back("lettuce_chopped");
            break;
        case IngredientType::Tomato:
            keys.push_back("tomato_chopped");
            break;
        }
    }
    return keys;
}

std::string Plate::matchBurgerTextureKey() const
{
    if (!hasIngredient(IngredientType::Bun) || !hasIngredient(IngredientType::Meat))
    {
        return "";
    }
    bool lettuce = hasIngredient(IngredientType::Lettuce);
    bool tomato = hasIngredient(IngredientType::Tomato);

    if (lettuce && tomato)
        return "ui_burger_full";
    if (lettuce)
        return "ui_burger_lettuce";
    if (tomato)
        return "ui_burger_tomato";
    return "ui_burger_simple";
}

void Plate::render(sf::RenderWindow &window,
                   const AssetManager &assets,
                   sf::Vector2f center,
                   float size) const
{
    if (state_ == PlateState::Dirty)
    {
        drawCenteredSprite(window, assets.getTexture("plate_dirty"), center, size);
        return;
    }

    drawCenteredSprite(window, assets.getTexture("plate_clean"), center, size);
    if (ingredients_.empty())
    {
        return;
    }

    std::string burgerKey = matchBurgerTextureKey();
    if (!burgerKey.empty())
    {
        drawCenteredSprite(window, assets.getTexture(burgerKey), center, size * BURGER_ON_PLATE_SCALE);
        return;
    }

    float itemSize = size * LAYER_SCALE;
    float offset = size * SALAD_OFFSET_RATIO;

    if (hasIngredient(IngredientType::Lettuce))
    {
        drawCenteredSprite(window, assets.getTexture("lettuce_chopped"),
                           {center.x - offset, center.y}, itemSize);
    }
    if (hasIngredient(IngredientType::Tomato))
    {
        drawCenteredSprite(window, assets.getTexture("tomato_chopped"),
                           {center.x + offset, center.y}, itemSize);
    }
    if (hasIngredient(IngredientType::Meat))
    {
        drawCenteredSprite(window, assets.getTexture("meat_cooked"), center, itemSize);
    }
    if (hasIngredient(IngredientType::Bun))
    {
        drawCenteredSprite(window, assets.getTexture("bun_top"),
                           {center.x, center.y + size * BUN_TOP_OFFSET_RATIO}, itemSize);
    }
}

Cup::Cup(DrinkType drink)
    : drink_(drink)
{
}

DrinkType Cup::getDrink() const
{
    return drink_;
}

void Cup::setDrink(DrinkType drink)
{
    drink_ = drink;
}

bool Cup::isEmpty() const
{
    return drink_ == DrinkType::Empty;
}

std::string Cup::getTextureKey() const
{
    switch (drink_)
    {
    case DrinkType::Empty:
        return "cup_empty";
    case DrinkType::Cola:
        return "cup_cola";
    case DrinkType::Orange:
        return "cup_orange";
    }
    return "cup_empty";
}

void Cup::render(sf::RenderWindow &window,
                 const AssetManager &assets,
                 sf::Vector2f center,
                 float size) const
{
    drawCenteredSprite(window, assets.getTexture(getTextureKey()), center, size);
}