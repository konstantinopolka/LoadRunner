# Phase 3 Summary – Input Handling

## Scope
Map SFML keyboard events to game actions, mirroring the original C# `HandleKeyPress`.

## Deliverables
- `Game::handleEvents()` – SFML event loop, dispatches keys per `GameState`
- `Engine::handleInput(sf::Keyboard::Key)` – processes one key and returns
  `GameEvent::None`, `GameEvent::Win`, or `GameEvent::Lose`

## Key Mappings
| Key   | Action |
|-------|--------|
| W     | Move up |
| A     | Move left |
| S     | Move down |
| D     | Move right |
| Z     | Dig pit below-left `(+1 row, -1 col)` |
| X     | Dig pit below-right `(+1 row, +1 col)` |
| Space | Teleport (consumes one charge) |
| Escape | Return to menu (handled in `Game`, not `Engine`) |

## Design Decisions
- **`sf::Keyboard::Key` enum** is passed through to `Engine` so the engine has
  no dependency on SFML event structures.
- The timer starts on the **first key press** inside a session, so idle time on
  the game screen before the first move is not counted.
- Invalid actions (blocked moves, insufficient teleports) produce feedback text in
  the HUD without changing game state.
