# LoadRunner – C++ / SFML Port Plan

## Overview
Port the original C# Windows-Forms LoadRunner game to C++ using SFML 2.x,
preserving all game mechanics while adding persistent statistics tracking.

## Technology Stack
- **Language**: C++17
- **Graphics/Input**: SFML 2.x (Simple and Fast Multimedia Library)
- **Build System**: CMake 3.16+
- **Compiler**: GCC / Clang with `-std=c++17`

## Project Structure
```
LoadRunner/
├── CMakeLists.txt          Build definition
├── src/
│   ├── Cell.hpp            Cell type enum + draw helper
│   ├── Area.hpp / .cpp     Grid generation and management
│   ├── Engine.hpp / .cpp   Core game logic
│   ├── Stats.hpp / .cpp    Phase 5 – persistence and statistics
│   ├── Game.hpp / .cpp     SFML window, game states, rendering
│   └── main.cpp            Entry point
└── docs/
    ├── CPP_SFML_PORT_PLAN.md   (this file)
    ├── phase01_summary.md
    ├── phase02_summary.md
    ├── phase03_summary.md
    ├── phase04_summary.md
    └── phase05_summary.md
```

## Implementation Phases

### Phase 1 – Core Data Structures and Game Logic
Implemented `Cell.hpp`, `Area.hpp/cpp`, and `Engine.hpp/cpp`.
- Faithful port of C# cell hierarchy (Wall, Empty, Player, Stair, GoldBar, Teleport)
- Grid generation: alternating wall rows, boundary walls, random stair placement
- Movement (WASD), gravity, pit digging (Z/X), teleport (Space)
- Win condition: all gold collected; Lose condition: player reaches bottom row

### Phase 2 – SFML Rendering
Implemented inside `Engine::draw()` and `Area::draw()`.
- Each cell drawn as a coloured rectangle matching the original C# colours
- HUD panel to the right of the grid: gold, teleports, steps, time

### Phase 3 – Input Handling
Implemented inside `Game::handleEvents()`.
- Keyboard input via `sf::Event::KeyPressed`
- ESC returns to menu during play

### Phase 4 – Game States and Level Progression
Implemented in `Game.hpp/cpp`.
- Three states: `Menu`, `Playing`, `GameOver`
- Menu shows title and all-time statistics
- Game-over screen shows session results and all-time records

### Phase 5 – Persistence and Statistics Tracking
Implemented in `Stats.hpp/cpp`.
- `SessionStats`: gold collected, steps, teleports used, time, win/loss flag
- `AllTimeStats`: total games, wins, losses, best score, fastest win time,
  cumulative gold/steps/teleports
- File format: simple `key=value` plain-text (`stats.txt` next to executable)
- Loaded at startup, updated and saved after every game session

## Build Instructions
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
./loadrunner
```

## Controls
| Key        | Action                     |
|------------|----------------------------|
| W / A / S / D | Move up / left / down / right |
| Z          | Dig pit below-left         |
| X          | Dig pit below-right        |
| Space      | Teleport (uses one charge) |
| Escape     | Return to menu             |

## Game Rules
1. Collect **all gold bars** to win.
2. The player **falls** downward through empty cells until resting on a wall or stair.
3. Pits dug with Z/X temporarily remove a wall; the previous pit refills as soon as the player moves.
4. Falling to the **bottom row** ends the game as a loss.
5. Teleport charges are collected by walking over Teleport cells.
