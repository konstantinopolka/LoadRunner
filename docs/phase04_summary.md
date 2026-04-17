# Phase 4 Summary – Game States and Level Progression

## Scope
Implement the three-screen game flow: main menu, active gameplay, and
end-of-game screen.

## Deliverables
- `GameState` enum (`Menu`, `Playing`, `GameOver`)
- `Game` class (`Game.hpp / Game.cpp`) – owns the SFML window, font, engine
  instance, and stats system; drives the render/event loop

## State Machine
```
  ┌──────────┐  Enter/Space  ┌─────────┐  Win/Lose  ┌──────────┐
  │  Menu    │──────────────►│ Playing │───────────►│ GameOver │
  └──────────┘               └─────────┘            └──────────┘
       ▲                          │ Esc                 │ Enter/Space
       │                          ▼                     │
       └──────────────────────── Menu ◄─────────────────┘  (Esc)
```

## Menu Screen
- Title "LOADRUNNER" in large red text
- All-time statistics summary (hidden on first run when no stats file exists)
- Instructions to start or quit

## Game-Over Screen
- "YOU WIN!" (green) or "GAME OVER" (red) headline
- Session summary: gold, steps, teleports, time
- All-time stats block
- Options to start a new game or return to menu

## Level Progression
Each new game creates a fresh `Engine` with the same grid parameters
(`10 × 10`, 10 stairs, 5 gold bars, 1 teleport charge).  Extending to
multi-level progression (harder grids) is left for a future phase.
