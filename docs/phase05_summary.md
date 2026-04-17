# Phase 5 Summary – Persistence and Statistics Tracking

## Scope
Track per-session statistics and persist cumulative all-time records between
game runs using a plain-text file.

## Deliverables
| File | Purpose |
|------|---------|
| `src/Stats.hpp` | `SessionStats`, `AllTimeStats` structs; `Stats` class API |
| `src/Stats.cpp` | File I/O (`load` / `save`), `recordSession`, `summaryText` |

## Data Tracked

### Per Session (`SessionStats`)
| Field | Description |
|-------|-------------|
| `goldCollected` | Gold bars picked up this run |
| `stepsTotal` | Total step count (moves + pit digs) |
| `teleportsUsed` | Teleport charges consumed |
| `timeSec` | Elapsed time in seconds (from first input to game end) |
| `won` | `true` = win; `false` = loss |

### All-Time (`AllTimeStats`)
| Field | Description |
|-------|-------------|
| `totalGames` | Total games played |
| `totalWins` | Total wins |
| `totalLosses` | Total losses |
| `bestScore` | Most gold collected in a single game |
| `bestWinTime` | Fastest winning run (seconds); 0 if no win yet |
| `totalGoldEver` | Cumulative gold across all runs |
| `totalStepsEver` | Cumulative steps across all runs |
| `totalTeleportsEver` | Cumulative teleports consumed |

## File Format (`stats.txt`)
```
# LoadRunner Statistics – auto-generated, do not edit manually
total_games=12
total_wins=7
total_losses=5
best_score=5
best_win_time=45.000
total_gold_ever=42
total_steps_ever=834
total_teleports=3
```
- Lines starting with `#` are comments (ignored on load).
- Unknown keys are silently ignored (forward-compatibility).
- Malformed values are skipped with no crash.

## Integration Points
- `Stats` is constructed in `Game` and loaded at startup.
- `Game::endGame(bool won)` captures `SessionStats` from the finished `Engine`
  and calls `Stats::recordSession()`, which updates `AllTimeStats` and writes
  the file immediately.
- The **Menu** and **GameOver** screens both display all-time stats via
  `Stats::allTime()`.

## Design Decisions
- Plain `key=value` text format – human-readable, easily diffed, no third-party
  serialisation library required.
- Stats file defaults to `"stats.txt"` in the working directory (next to the
  executable when launched from the build folder).
- The path can be customised by passing a different string to the `Stats`
  constructor.
- On write failure (e.g., read-only filesystem) the game continues silently;
  no exception is propagated to the caller.
