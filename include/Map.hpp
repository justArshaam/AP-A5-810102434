#ifndef MAP_HPP
#define MAP_HPP

#include "AssetManager.hpp"
#include "Station.hpp"

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <vector>

enum class TileKind
{
    Wall,
    Floor,
    Table,
    BreadDispenser,
    BurgerDispenser,
    LettuceDispenser,
    TomatoDispenser,
    CuttingBoard,
    Grill,
    SodaBlack,
    SodaOrange,
    PlateStation,
    CupStation,
    Sink,
    Delivery,
    Trash
};

struct Tile
{
    TileKind kind;
    bool walkable;
    bool interactable;
    std::string textureKey;
};

class Map
{
public:
    void loadFromFile(const std::string &filePath, DeliveryCallback onDelivery = nullptr);
    void update(float dt);
    void render(sf::RenderWindow &window, const AssetManager &assets) const;
    void renderOverlays(sf::RenderWindow &window) const;
    void renderTileHighlight(sf::RenderWindow &window, int row, int col) const;

    bool isValidCell(int row, int col) const;
    bool isWalkable(int row, int col) const;
    bool isInteractable(int row, int col) const;
    const Tile &getTile(int row, int col) const;
    Station *getStation(int row, int col);
    const Station *getStation(int row, int col) const;

    int getRows() const;
    int getCols() const;
    int getTileSize() const;
    sf::Vector2f getOffset() const;
    sf::Vector2f gridToWorldCenter(int row, int col) const;
    sf::Vector2i worldToGrid(sf::Vector2f position) const;
    sf::Vector2i findSpawnCell() const;

private:
    Tile createTileFromSymbol(char symbol, int &dispenserIndex, int &sodaIndex) const;
    void buildStations();
    std::unique_ptr<Station> createStationForTile(TileKind kind, int plateAllowance) const;
    void computeLayout();
    void drawSpriteInCell(sf::RenderWindow &window, const sf::Texture &texture, int row, int col) const;

    std::vector<std::vector<Tile>> grid_;
    std::vector<std::vector<std::unique_ptr<Station>>> stations_;
    DeliveryCallback deliveryCallback_;
    int rows_ = 0;
    int cols_ = 0;
    int tileSize_ = 0;
    int offsetX_ = 0;
    int offsetY_ = 0;
};
#endif