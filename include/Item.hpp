#ifndef ITEM_HPP
#define ITEM_HPP

#include "AssetManager.hpp"

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

enum class IngredientType
{
    Bun,
    Meat,
    Lettuce,
    Tomato
};

enum class IngredientState
{
    Raw,
    Chopped,
    Cooked,
    Burnt,
    Ready
};

enum class PlateState
{
    Clean,
    Dirty
};

enum class DrinkType
{
    Empty,
    Cola,
    Orange
};

class Item
{
public:
    virtual ~Item() = default;
    virtual void render(sf::RenderWindow &window,
                        const AssetManager &assets,
                        sf::Vector2f center,
                        float size) const = 0;

protected:
    static void drawCenteredSprite(sf::RenderWindow &window,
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
    std::string getTextureKey() const;

    void render(sf::RenderWindow &window,
                const AssetManager &assets,
                sf::Vector2f center,
                float size) const override;

private:
    IngredientType type_;
    IngredientState state_;
};

class Plate : public Item
{
public:
    explicit Plate(PlateState state = PlateState::Clean);

    PlateState getState() const;
    void setState(PlateState state);

    bool isEmpty() const;
    bool hasIngredient(IngredientType type) const;
    bool canAddIngredient(const Ingredient &ingredient) const;
    bool addIngredient(const Ingredient &ingredient);
    void clearIngredients();
    std::vector<std::string> getRecipeKeys() const;

    void render(sf::RenderWindow &window,
                const AssetManager &assets,
                sf::Vector2f center,
                float size) const override;

private:
    std::string matchBurgerTextureKey() const;

    PlateState state_;
    std::vector<IngredientType> ingredients_;
};

class Cup : public Item
{
public:
    explicit Cup(DrinkType drink = DrinkType::Empty);

    DrinkType getDrink() const;
    void setDrink(DrinkType drink);
    bool isEmpty() const;
    std::string getTextureKey() const;

    void render(sf::RenderWindow &window,
                const AssetManager &assets,
                sf::Vector2f center,
                float size) const override;

private:
    DrinkType drink_;
};

#endif