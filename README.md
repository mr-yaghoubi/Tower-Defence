# Bloooooons Defence

![C++20](https://img.shields.io/badge/C%2B%2B-20-blue)
![SFML](https://img.shields.io/badge/SFML-3.x-green)

A 2D tower defence game written in C++ with SFML. Defend your base from waves of balloons by buying and placing towers on the grass tiles around the path. Pop every balloon before it reaches the end of the road — survive all three waves to win.

## Screenshots

![Game board with towers, the shop, and tower stats](https://cdn.jsdelivr.net/gh/AmirrezaDaei/APS04-A5-Tower-Defence@main/screenshots/start.png)

| Wave 2 | Wave 3 |
| :---: | :---: |
| ![Wave 2 with normal, pregnant, and frozen balloons](https://cdn.jsdelivr.net/gh/AmirrezaDaei/APS04-A5-Tower-Defence@main/screenshots/gameplay-wave2.png) | ![Wave 3 with fire, ice, and cannon towers in action](https://cdn.jsdelivr.net/gh/AmirrezaDaei/APS04-A5-Tower-Defence@main/screenshots/gameplay-wave3.png) |

## Gameplay

- **Health:** 100 HP. Each balloon that reaches the finish line costs 2 HP.
- **Money:** start with 200 coins and earn 20 coins for every balloon you pop.
- **Waves:** there are 3 attack waves. A new wave starts 10 seconds after the previous one is cleared.
- **Victory:** clear all 3 waves without letting your health reach zero.
- **Defeat:** your health reaches zero, or balloons slip past your defence.

### Enemies

| Enemy | Description |
| --- | --- |
| Red normal balloon | Standard balloon that follows the path. |
| Pregnant balloon | When popped, splits into two fast purple balloons that continue along the path. |

### Towers

| Tower | Cost | Range | Cooldown | Effect |
| --- | ---: | ---: | ---: | --- |
| **Fire Tower** (normal shooter) | 50 | 120 | 2.0 s | Pops a single target. |
| **Ice Tower** (ice shooter) | 170 | 100 | 2.0 s | Freezes a balloon in place for 1 second. |
| **Cannon** | 400 | 80 | 3.0 s | Fires an explosive shot that pops every balloon within a 50 px radius. |

Towers rotate toward their target and only fire once they are aimed at it. Each tower can occupy one grass tile, and the game prevents you from spending more money than you have.

### Attack Waves

| Wave | Normal balloons | Pregnant balloons | Spawn gap |
| --- | ---: | ---: | --- |
| 1 | 5 | 0 | 500–700 ms |
| 2 | 10 | 5 | 400–600 ms |
| 3 | 15 | 10 | 200–400 ms |

## Controls

| Action | Input |
| --- | --- |
| Select a tower in the shop | Left-click its icon |
| Place the selected tower | Left-click an empty grass tile |
| Cancel tower placement | Right-click |
| View tower stats | Hover over a tower icon in the shop |
| Close the game | Close the window |

The map and side panel are displayed at the same time: the scoreboard shows the current round, money, and health bar, while the shop lets you buy and place towers.

## Project Structure

```
.
├── assets/
│   ├── fonts/                 # Fonts used for UI text
│   ├── music & soundTracks/   # Music and sound effects
│   └── sprites/               # Balloons, towers, tiles, rays, etc.
├── include/                   # Header files
│   ├── balloon.hpp            # Balloon types, movement, freeze and pop states
│   ├── constants.hpp          # Game constants, paths, enums and helpers
│   ├── game.hpp               # Main game loop and wave handling
│   ├── map.hpp                # Map loading, path following and tower placement
│   ├── scoreboard.hpp         # Round, money and health UI
│   ├── shop.hpp               # Tower shop
│   ├── soundmanager.hpp       # Sound loading and pooling
│   ├── texturemanager.hpp     # Texture caching
│   ├── tile.hpp               # Path/grass tiles
│   ├── tower.hpp              # Tower hierarchy (Fire, Ice, Cannon)
│   └── waves_config.hpp       # Wave definitions
├── settings/
│   ├── map.txt                # Tile map
│   └── towers.csv             # Tower stats
├── src/                       # Source files
├── Makefile                   # Build and formatting targets
└── TD                         # Prebuilt Linux executable
```

## Requirements

- A C++20 compiler (e.g. `g++`)
- SFML 3.x development libraries: graphics, window, system, audio

On Debian/Ubuntu:

```bash
sudo apt install g++ make libsfml-dev
```

## Build

```bash
make
```

This compiles all sources in `src/` into `build/*.o` and links the game as `./TD`.

Other targets:

```bash
make format   # Format the code with clang-format
make clean    # Remove object files and the executable
```

## Run

From the repository root:

```bash
./TD
```

The game loads `assets/`, `settings/map.txt`, and `settings/towers.csv` relative to the working directory, so run it from the repository root.

## Configuration

### Map (`settings/map.txt`)

Each character is one tile, and the grid size determines the window size (`TILE_SIZE = 75`).

| Character | Meaning |
| --- | --- |
| `-` | Grass (tower can be placed here) |
| `O` | Path |
| `S` | Balloon spawn point |
| `F` | Finish point |

### Towers (`settings/towers.csv`)

```csv
name,price,radius,cooldown
normal_shooter,50,120,2
ice_shooter,170,100,2
cannon,400,80,3
```

- `name` matches the sprite filename in `assets/sprites/<name>.png`
- `price` is the purchase cost
- `radius` is the attack range in pixels
- `cooldown` is the time between shots in seconds

## Assets and Credits

All sprites, fonts, and audio files are stored in `assets/`. The project uses SFML for windowing, graphics, audio, and input.
