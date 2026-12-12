#ifndef ITEM_HPP
#define ITEM_HPP

#include "AssetManager.hpp"

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

enum class IngredientType
{
    Bun,
    Tomato,
    Lettuce,
    Meat
};

enum class IngredientState
{
    Raw,
    Chopped,
    Cooked,
    Burnt,
    Ready
};

enum class DrinkType
{
    None,
    Cola,
    Orange
};

class Item
{
public:
    virtual ~Item() = default;

    virtual std::string getTextureKey() const = 0;
    virtual void render(sf::RenderWindow &window,
                        const AssetManager &assets,
                        sf::Vector2f center,
                        float size) const;

protected:
    static void drawCenteredTexture(sf::RenderWindow &window,
                                    const sf::Texture &texture,
                                    sf::Vector2f center,
                                    float size);
};

class Ingredient : public Item
{
public:
    explicit Ingredient(IngredientType type);

    IngredientType getType() const;
    IngredientState getState() const;
    void setState(IngredientState state);

    bool isReadyForPlate() const;
    bool canBeChopped() const;
    bool canBeGrilled() const;
    std::string getRecipeTag() const;
    std::string getTextureKey() const override;

private:
    IngredientType type_;
    IngredientState state_;
};

class Plate : public Item
{
public:
    Plate() = default;

    bool isDirty() const;
    void setDirty(bool dirty);
    bool isEmpty() const;

    bool canAdd(const Ingredient &ingredient) const;
    bool addIngredient(const Ingredient &ingredient);
    void clearContents();

    std::vector<std::string> getContentTags() const;
    std::string getTextureKey() const override;
    void render(sf::RenderWindow &window,
                const AssetManager &assets,
                sf::Vector2f center,
                float size) const override;

private:
    bool hasIngredientType(IngredientType type) const;

    bool dirty_ = false;
    std::vector<Ingredient> contents_;
};

class Cup : public Item
{
public:
    Cup() = default;

    bool isEmpty() const;
    DrinkType getDrink() const;
    void fill(DrinkType drink);

    std::string getRecipeTag() const;
    std::string getTextureKey() const override;

private:
    DrinkType drink_ = DrinkType::None;
};

#endif