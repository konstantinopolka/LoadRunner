# Phase 1 Summary – Core Data Structures and Game Logic

## Scope
Implement the foundational C++ types that mirror the C# class hierarchy,
and implement all game rules in `Engine`.

## Deliverables
| File | Purpose |
|------|---------|
| `src/Cell.hpp` | `CellType` enum; `Cell` struct with draw helper |
| `src/Area.hpp/cpp` | Grid construction (alternating walls, stairs, pickups) |
| `src/Engine.hpp/cpp` | Input handling, movement, gravity, pits, teleport, win/lose |

## Key Design Decisions
- **`Cell` is a plain struct** (not a class hierarchy) – simpler than the C# abstract
  class tree while preserving all required behaviour.
- **`CellType` enum** replaces the C# `is`/`instanceof` checks.
- **`Area` stores `Cell` by value** in a 2-D `std::vector`, avoiding heap allocation
  per cell.
- Grid generation is **seeded with `std::random_device`** for true randomness each run.
- Boundary-column and bottom-row limits are enforced in `Area::at()` (returns a
  Wall cell for out-of-bounds accesses).

## Gameplay Rules Implemented
- Alternating wall rows (matches `fillAreaWalls` in the original C#)
- Stairs placed on Wall cells; the Empty cell immediately below also becomes a Stair
- Gravity loop: player falls while cell below is passable and not a Stair, and player
  is not standing on a Stair
- Pit digging: only into Wall cells, not on boundary columns; previous pit refills
  on the player's next successful move
- Teleport: teleports to a random passable cell, consumes one charge
- **Win**: `points >= userGoldBars`
- **Lose**: `playerRow >= height - 1`
