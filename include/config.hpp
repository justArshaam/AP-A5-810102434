#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <map>
#include <string>
#include <vector>

namespace Setting
{

    constexpr unsigned int WINDOW_WIDTH = 1024;
    constexpr unsigned int WINDOW_HEIGHT = 720;
    constexpr unsigned int FPS_LIMIT = 60;
    inline const std::string WINDOW_TITLE = "Overcooked";

    constexpr int TILE_SIZE = 64;
    constexpr int HUD_HEIGHT = 200;
    constexpr int MAP_OFFSET_X = 0;
    constexpr int MAP_OFFSET_Y = 220;

    constexpr float CHEF_SPEED = 240.0f;
    constexpr float CHEF_SIZE = 52.0f;

    constexpr float SHIFT_DURATION_SEC = 180.0f;
    constexpr int INITIAL_SATISFACTION = 70;
    constexpr int MAX_SATISFACTION = 100;
    constexpr int MIN_SATISFACTION = 0;

    constexpr int BASE_ORDER_SCORE = 50;
    constexpr int SPEED_BONUS_SCORE = 20;
    constexpr int WRONG_DELIVERY_PENALTY = 15;

    constexpr int DELIVERY_SATISFACTION_GAIN = 5;
    constexpr int SPEED_SATISFACTION_BONUS = 2;
    constexpr int WRONG_SATISFACTION_LOSS = 7;
    constexpr int EXPIRED_SATISFACTION_LOSS = 10;

    constexpr int INITIAL_PLATE_COUNT = 4;

    constexpr int MAX_ACTIVE_ORDERS = 4;
    constexpr float ORDER_SPAWN_INTERVAL_MIN = 8.0f;
    constexpr float ORDER_SPAWN_INTERVAL_MAX = 14.0f;
    constexpr float ORDER_GREEN_THRESHOLD = 0.50f;
    constexpr float ORDER_YELLOW_THRESHOLD = 0.20f;

    constexpr float CHOP_TIME = 3.0f;
    constexpr float COOK_TIME = 5.0f;
    constexpr float BURN_TIME = 6.0f;
    constexpr float WASH_TIME = 3.5f;
    constexpr float SODA_FILL_TIME = 2.0f;
    constexpr float DIRTY_PLATE_RETURN_DELAY = 8.0f;

    constexpr char TILE_WALL = 'W';
    constexpr char TILE_FLOOR = 'F';
    constexpr char TILE_TABLE = 'C';
    constexpr char TILE_DISPENSER = 'D';
    constexpr char TILE_CUTTING = 'K';
    constexpr char TILE_GRILL = 'S';
    constexpr char TILE_SODA = 'M';
    constexpr char TILE_PLATES = 'P';
    constexpr char TILE_CUPS = 'U';
    constexpr char TILE_SINK = 'N';
    constexpr char TILE_DELIVERY = 'O';
    constexpr char TILE_TRASH = 'T';

    inline const std::string MAP_PATH = "assets/map.txt";
    inline const std::string FONT_PATH = "assets/font.ttf";

    inline const std::map<std::string, std::string> TEXTURE_PATHS = {
        {"chef", "assets/chef.png"},
        {"wall", "assets/station.png"},
        {"floor", "assets/floor.png"},
        {"table_1", "assets/table 1.png"},
        {"table_2", "assets/table 2.png"},
        {"table_3", "assets/table 3.png"},
        {"bread_station", "assets/bread station.png"},
        {"burger_station", "assets/burger station.png"},
        {"lettuce_station", "assets/lettuce station.png"},
        {"tomato_station", "assets/tomato station.png"},
        {"cutting_table", "assets/cutting table.png"},
        {"grill", "assets/grill 2.png"},
        {"soda_black_station", "assets/soda machine black.png"},
        {"soda_orange_station", "assets/soda machine orange.png"},
        {"plate_station", "assets/plate station.png"},
        {"cup_station", "assets/cup station.png"},
        {"sink", "assets/sink.png"},
        {"delivery", "assets/exit.png"},
        {"trash", "assets/trash.png"},
        {"bun", "assets/bread.png"},
        {"bun_top", "assets/bread top.png"},
        {"meat_raw", "assets/undercooked burger.png"},
        {"meat_cooked", "assets/cooked burger.png"},
        {"meat_burnt", "assets/overcooked burger.png"},
        {"lettuce_raw", "assets/lettuce.png"},
        {"lettuce_chopped", "assets/lettuce cut.png"},
        {"tomato_raw", "assets/tomato.png"},
        {"tomato_chopped", "assets/tomato cut.png"},
        {"plate_clean", "assets/plate.png"},
        {"plate_dirty", "assets/dirty plate.png"},
        {"cup_empty", "assets/empty cup.png"},
        {"cup_cola", "assets/full cup black.png"},
        {"cup_orange", "assets/full cup orange.png"},
        {"ui_burger_simple", "assets/burger ui 1.png"},
        {"ui_burger_lettuce", "assets/burger ui 2.png"},
        {"ui_burger_tomato", "assets/burger ui 3.png"},
        {"ui_burger_full", "assets/burger ui 4.png"}};

    struct RecipeConfig
    {
        std::string name;
        std::vector<std::string> required_items;
        std::string ui_texture_key;
        float time_limit;
        int base_score;
    };

    inline const std::vector<RecipeConfig> RECIPES = {
        {"Cola", {"cup_cola"}, "cup_cola", 35.0f, 30},
        {"Orange Soda", {"cup_orange"}, "cup_orange", 35.0f, 30},
        {"Salad", {"lettuce_chopped", "tomato_chopped"}, "", 45.0f, 45},
        {"Simple Burger", {"bun", "meat_cooked"}, "ui_burger_simple", 50.0f, 50},
        {"Burger Lettuce", {"bun", "meat_cooked", "lettuce_chopped"}, "ui_burger_lettuce", 60.0f, 65},
        {"Burger Tomato", {"bun", "meat_cooked", "tomato_chopped"}, "ui_burger_tomato", 60.0f, 65},
        {"Full Burger", {"bun", "meat_cooked", "lettuce_chopped", "tomato_chopped"}, "ui_burger_full", 75.0f, 80}};

}

#endif