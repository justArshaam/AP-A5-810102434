#include "Item.hpp"

#include <algorithm>

namespace
{
    constexpr float PLATE_CONTENT_SCALE = 0.78f;
    constexpr float LAYER_STEP_RATIO = 0.06f;
}

void Item::render(sf::RenderWindow &window,
                  const AssetManager &assets,
                  sf::Vector2f center,
                  float size) const
{
    drawCenteredTexture(window, assets.getTexture(getTextureKey()), center, size);
}

void Item::drawCenteredTexture(sf::RenderWindow &window,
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
    return state_ == IngredientState::Ready ||
           state_ == IngredientState::Chopped ||
           state_ == IngredientState::Cooked;
}

bool Ingredient::canBeChopped() const
{
    return state_ == IngredientState::Raw &&
           (type_ == IngredientType::Tomato || type_ == IngredientType::Lettuce);
}

bool Ingredient::canBeGrilled() const
{
    return state_ == IngredientState::Raw && type_ == IngredientType::Meat;
}

std::string Ingredient::getRecipeTag() const
{
    return getTextureKey();
}

std::string Ingredient::getTextureKey() const
{
    switch (type_)
    {
    case IngredientType::Bun:
        return "bun";
    case IngredientType::Tomato:
        return state_ == IngredientState::Chopped ? "tomato_chopped" : "tomato_raw";
    case IngredientType::Lettuce:
        return state_ == IngredientState::Chopped ? "lettuce_chopped" : "lettuce_raw";
    case IngredientType::Meat:
        if (state_ == IngredientState::Cooked)
            return "meat_cooked";
        if (state_ == IngredientState::Burnt)
            return "meat_burnt";
        return "meat_raw";
    }
    return "bun";
}

bool Plate::isDirty() const
{
    return dirty_;
}

void Plate::setDirty(bool dirty)
{
    dirty_ = dirty;
    if (dirty_)
    {
        contents_.clear();
    }
}

bool Plate::isEmpty() const
{
    return contents_.empty();
}

bool Plate::canAdd(const Ingredient &ingredient) const
{
    return !dirty_ &&
           ingredient.isReadyForPlate() &&
           !hasIngredientType(ingredient.getType());
}

bool Plate::addIngredient(const Ingredient &ingredient)
{
    if (!canAdd(ingredient))
    {
        return false;
    }
    contents_.push_back(ingredient);
    return true;
}

void Plate::clearContents()
{
    contents_.clear();
}

std::vector<std::string> Plate::getContentTags() const
{
    std::vector<std::string> tags;
    tags.reserve(contents_.size());
    for (const auto &item : contents_)
    {
        tags.push_back(item.getRecipeTag());
    }
    std::sort(tags.begin(), tags.end());
    return tags;
}

std::string Plate::getTextureKey() const
{
    return dirty_ ? "plate_dirty" : "plate_clean";
}

void Plate::render(sf::RenderWindow &window,
                   const AssetManager &assets,
                   sf::Vector2f center,
                   float size) const
{
    drawCenteredTexture(window, assets.getTexture(getTextureKey()), center, size);
    if (dirty_ || contents_.empty())
    {
        return;
    }

    float contentSize = size * PLATE_CONTENT_SCALE;
    float layerStep = size * LAYER_STEP_RATIO;
    float currentOffsetY = 0.0f;

    auto drawLayer = [&](const std::string &textureKey)
    {
        drawCenteredTexture(
            window,
            assets.getTexture(textureKey),
            {center.x, center.y - currentOffsetY},
            contentSize);
        currentOffsetY += layerStep;
    };

    bool hasBun = hasIngredientType(IngredientType::Bun);
    if (hasBun)
    {
        drawLayer("bun");
    }
    if (hasIngredientType(IngredientType::Meat))
    {
        drawLayer("meat_cooked");
    }
    if (hasIngredientType(IngredientType::Lettuce))
    {
        drawLayer("lettuce_chopped");
    }
    if (hasIngredientType(IngredientType::Tomato))
    {
        drawLayer("tomato_chopped");
    }
    if (hasBun && contents_.size() > 1)
    {
        drawLayer("bun_top");
    }
}

bool Plate::hasIngredientType(IngredientType type) const
{
    for (const auto &item : contents_)
    {
        if (item.getType() == type)
        {
            return true;
        }
    }
    return false;
}

bool Cup::isEmpty() const
{
    return drink_ == DrinkType::None;
}

DrinkType Cup::getDrink() const
{
    return drink_;
}

void Cup::fill(DrinkType drink)
{
    drink_ = drink;
}

std::string Cup::getRecipeTag() const
{
    return getTextureKey();
}

std::string Cup::getTextureKey() const
{
    switch (drink_)
    {
    case DrinkType::Cola:
        return "cup_cola";
    case DrinkType::Orange:
        return "cup_orange";
    case DrinkType::None:
        return "cup_empty";
    }
    return "cup_empty";
}