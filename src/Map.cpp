#include "Map.hpp"
#include "Config.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <stdexcept>

namespace
{
    constexpr int DISPENSER_VARIANT_COUNT = 4;
    constexpr int SODA_VARIANT_COUNT = 2;
}

void Map::loadFromFile(const std::string &filePath)
{
    std::ifstream file(filePath);
    if (!file.is_open())
    {
        throw std::runtime_error("Failed to open map file: " + filePath);
    }

    grid_.clear();
    std::string line;
    int dispenserIndex = 0;
    int sodaIndex = 0;

    while (std::getline(file, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        if (line.empty())
        {
            continue;
        }

        std::vector<Tile> rowTiles;
        rowTiles.reserve(line.size());
        for (char symbol : line)
        {
            rowTiles.push_back(createTileFromSymbol(symbol, dispenserIndex, sodaIndex));
        }
        grid_.push_back(std::move(rowTiles));
    }

    if (grid_.empty() || grid_.front().empty())
    {
        throw std::runtime_error("Map file is empty: " + filePath);
    }

    rows_ = static_cast<int>(grid_.size());
    cols_ = static_cast<int>(grid_.front().size());
    for (const auto &row : grid_)
    {
        if (static_cast<int>(row.size()) != cols_)
        {
            throw std::runtime_error("Map rows must have equal lengths: " + filePath);
        }
    }

    computeLayout();
}

Tile Map::createTileFromSymbol(char symbol, int &dispenserIndex, int &sodaIndex) const
{
    switch (symbol)
    {
    case Setting::TILE_WALL:
        return {TileKind::Wall, false, false, "wall"};
    case Setting::TILE_FLOOR:
        return {TileKind::Floor, true, false, "floor"};
    case Setting::TILE_TABLE:
        return {TileKind::Table, false, true, "table_2"};
    case Setting::TILE_CUTTING:
        return {TileKind::CuttingBoard, false, true, "cutting_table"};
    case Setting::TILE_GRILL:
        return {TileKind::Grill, false, true, "grill"};
    case Setting::TILE_PLATES:
        return {TileKind::PlateStation, false, true, "plate_station"};
    case Setting::TILE_CUPS:
        return {TileKind::CupStation, false, true, "cup_station"};
    case Setting::TILE_SINK:
        return {TileKind::Sink, false, true, "sink"};
    case Setting::TILE_DELIVERY:
        return {TileKind::Delivery, false, true, "delivery"};
    case Setting::TILE_TRASH:
        return {TileKind::Trash, false, true, "trash"};
    case Setting::TILE_DISPENSER:
    {
        int variant = dispenserIndex % DISPENSER_VARIANT_COUNT;
        ++dispenserIndex;
        if (variant == 0)
            return {TileKind::BreadDispenser, false, true, "bread_station"};
        if (variant == 1)
            return {TileKind::BurgerDispenser, false, true, "burger_station"};
        if (variant == 2)
            return {TileKind::LettuceDispenser, false, true, "lettuce_station"};
        return {TileKind::TomatoDispenser, false, true, "tomato_station"};
    }
    case Setting::TILE_SODA:
    {
        int variant = sodaIndex % SODA_VARIANT_COUNT;
        ++sodaIndex;
        if (variant == 0)
            return {TileKind::SodaBlack, false, true, "soda_black_station"};
        return {TileKind::SodaOrange, false, true, "soda_orange_station"};
    }
    default:
        throw std::runtime_error(std::string("Unknown map tile symbol: ") + symbol);
    }
}

void Map::computeLayout()
{
    int availableWidth = static_cast<int>(Setting::WINDOW_WIDTH);
    int availableHeight = static_cast<int>(Setting::WINDOW_HEIGHT) - Setting::HUD_HEIGHT;

    tileSize_ = std::min(availableWidth / cols_, availableHeight / rows_);
    offsetX_ = (availableWidth - cols_ * tileSize_) / 2;
    offsetY_ = Setting::HUD_HEIGHT + (availableHeight - rows_ * tileSize_) / 2;
}

void Map::render(sf::RenderWindow &window, const AssetManager &assets) const
{
    const sf::Texture &floorTexture = assets.getTexture("floor");

    for (int row = 0; row < rows_; ++row)
    {
        for (int col = 0; col < cols_; ++col)
        {
            drawSpriteInCell(window, floorTexture, row, col);
            const Tile &tile = grid_[row][col];
            if (tile.kind != TileKind::Floor)
            {
                drawSpriteInCell(window, assets.getTexture(tile.textureKey), row, col);
            }
        }
    }
}

void Map::drawSpriteInCell(sf::RenderWindow &window, const sf::Texture &texture, int row, int col) const
{
    sf::Sprite sprite(texture);
    sf::Vector2u texSize = texture.getSize();
    float scaleX = static_cast<float>(tileSize_) / static_cast<float>(texSize.x);
    float scaleY = static_cast<float>(tileSize_) / static_cast<float>(texSize.y);

    sprite.setScale({scaleX, scaleY});
    sprite.setPosition({static_cast<float>(offsetX_ + col * tileSize_),
                        static_cast<float>(offsetY_ + row * tileSize_)});
    window.draw(sprite);
}

bool Map::isValidCell(int row, int col) const
{
    return row >= 0 && row < rows_ && col >= 0 && col < cols_;
}

bool Map::isWalkable(int row, int col) const
{
    return isValidCell(row, col) && grid_[row][col].walkable;
}

bool Map::isInteractable(int row, int col) const
{
    return isValidCell(row, col) && grid_[row][col].interactable;
}

const Tile &Map::getTile(int row, int col) const
{
    if (!isValidCell(row, col))
    {
        throw std::out_of_range("Map cell out of range");
    }
    return grid_[row][col];
}

int Map::getRows() const
{
    return rows_;
}

int Map::getCols() const
{
    return cols_;
}

int Map::getTileSize() const
{
    return tileSize_;
}

sf::Vector2f Map::getOffset() const
{
    return {static_cast<float>(offsetX_), static_cast<float>(offsetY_)};
}

sf::Vector2f Map::gridToWorldCenter(int row, int col) const
{
    return {
        static_cast<float>(offsetX_ + col * tileSize_) + static_cast<float>(tileSize_) * 0.5f,
        static_cast<float>(offsetY_ + row * tileSize_) + static_cast<float>(tileSize_) * 0.5f};
}

sf::Vector2i Map::worldToGrid(sf::Vector2f position) const
{
    int col = static_cast<int>(std::floor((position.x - static_cast<float>(offsetX_)) / static_cast<float>(tileSize_)));
    int row = static_cast<int>(std::floor((position.y - static_cast<float>(offsetY_)) / static_cast<float>(tileSize_)));
    return {col, row};
}