# Overcooked (AP-A5)

A 2D kitchen simulation game inspired by *Overcooked*, written in **C++20** using **SFML 3**. The player manages a cafeteria kitchen shift, prepares burgers, salads, and drinks, washes returned dishes, and fulfills incoming orders before student satisfaction hits zero.

## Requirements

- A C++20-compatible compiler (`g++`)
- **SFML 3.x** (`sfml-graphics`, `sfml-window`, `sfml-system`, `sfml-audio`)
- GNU `make`

## Build & Run

```bash
make        # Compile the project and generate ./Overcooked
make run    # Build (if needed) and launch the game
make clean  # Remove build artifacts and executable
```

## Controls

| Key | Action |
| :--- | :--- |
| `W` `A` `S` `D` | Move and rotate the chef |
| `Space` | Pick up, place, combine on plates, deliver, or discard items |
| `F` (Hold) | Chop vegetables, fill soda cups, or wash dirty plates |
| `R` | Restart the shift (on Win / Game Over screen) |
| `Esc` | Exit the game |

## Gameplay Mechanics

- **Shift & Win/Loss Conditions:** Each shift lasts **180 seconds** and starts at **70% satisfaction**. Surviving the shift with satisfaction above 0% wins the game; dropping to 0% ends the shift immediately.
- **Orders & Scoring:** Up to 4 active orders appear in the HUD with color-coded countdown timers (Green > 50%, Yellow 20–50%, Red < 20%).
  - **Correct delivery:** Base recipe score + `5%` satisfaction. Delivering while the timer is green grants a `+20` speed bonus and `+2%` extra satisfaction.
  - **Wrong delivery:** `-15` score, `-7%` satisfaction, and removes the most urgent active order.
  - **Expired order:** `-10%` satisfaction.
- **Cooking & Plates:**
  - **Cutting Board (`K`):** Hold `F` (`3s`) to chop raw lettuce or tomato.
  - **Grill (`S`):** Cooks raw meat automatically (`5s`). Leaving cooked meat on the grill for `6s` burns it and triggers a warning indicator; burnt meat must be thrown in the trash.
  - **Soda Machines (`M`):** Hold `F` (`2s`) with an empty cup to fill Cola or Orange Soda.
  - **Plates & Sink (`P`, `O`, `N`):** The kitchen starts with **4 clean plates**. Delivered plates return dirty to the delivery counter after `8s` and must be washed at the sink (`3.5s` hold `F`) before reuse.

### Recipes

| Order | Required Items | Time Limit | Base Score |
| :--- | :--- | :---: | :---: |
| Cola | Cola Cup | 25s | 25 |
| Orange Soda | Orange Soda Cup | 25s | 25 |
| Simple Burger | Bun + Cooked Meat | 45s | 45 |
| Salad | Chopped Lettuce + Chopped Tomato | 55s | 55 |
| Burger Lettuce | Bun + Cooked Meat + Chopped Lettuce | 70s | 70 |
| Burger Tomato | Bun + Cooked Meat + Chopped Tomato | 70s | 70 |
| Full Burger | Bun + Cooked Meat + Chopped Lettuce + Chopped Tomato | 90s | 90 |

## Map Format (`assets/map.txt`)

The kitchen layout is loaded dynamically from `assets/map.txt` and scaled to fit beneath the HUD.

| Symbol | Tile / Station |
| :---: | :--- |
| `W` | Wall |
| `F` | Walkable Floor |
| `C` | Counter / Table (supports two-way plate assembly) |
| `D` | Ingredient Dispenser (cycles through Bread, Meat, Lettuce, Tomato) |
| `K` | Cutting Board |
| `S` | Grill |
| `M` | Soda Machine (cycles through Cola, Orange) |
| `P` | Clean Plate Stack |
| `U` | Empty Cup Dispenser |
| `N` | Sink |
| `O` | Delivery Counter (and dirty plate return) |
| `T` | Trash Bin |

## Project Architecture

```text
.
├── Makefile
├── assets/                 # Sprites, font.ttf, and map.txt
├── include/
│   ├── AssetManager.hpp    # Texture and font loading/caching
│   ├── Chef.hpp            # Movement, collision, facing, and held item
│   ├── Config.hpp          # Centralized rules, timings, paths, and recipes
│   ├── Game.hpp            # Main game loop, input dispatch, and state coordination
│   ├── HUD.hpp             # Order cards, status bar, satisfaction stars, end screens
│   ├── Item.hpp            # Polymorphic Item hierarchy (Ingredient, Plate, Cup)
│   ├── Map.hpp             # Map parser, tile/station ownership, auto-layout
│   ├── OrderManager.hpp    # Order queue, recipe matching, scoring, and shift timer
│   ├── ProcessingStations.hpp  # CuttingBoard, Grill, SodaMachine, Sink, Delivery
│   └── Station.hpp         # Base Station interface and basic stations (Table, Dispenser, Plate, Cup, Trash)
└── src/                    # Corresponding .cpp implementations and main.cpp
```

### Design Highlights

- **Polymorphic Hierarchies:** Both `Item` and `Station` use virtual interfaces so `Game` interacts with any station via `onInteract()` and `onAction()` without type-switching.
- **Unique Ownership (`std::unique_ptr`):** Items move strictly between the chef and stations via `std::move`, preventing accidental copies or memory leaks.
- **Decoupled Delivery (`DeliveryCallback`):** `DeliveryStation` reports delivered item keys through a `std::function` callback wired by `Game` to `OrderManager`, keeping station classes independent of scoring logic.
- **Centralized Configuration:** Timings, map symbols, asset paths, and recipe balances live in `Setting` (`include/Config.hpp`).