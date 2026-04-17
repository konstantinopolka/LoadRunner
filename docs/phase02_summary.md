# Phase 2 Summary – SFML Rendering

## Scope
Render the game grid and a statistics HUD panel using SFML 2.x coloured rectangles
and text, matching the visual style of the original C# Windows-Forms version.

## Deliverables
- `Area::draw(sf::RenderWindow&)` – iterates every cell and calls `Cell::draw()`
- `Cell::draw(sf::RenderWindow&)` – draws a filled, outlined rectangle at the cell's
  pixel position (`col * SIZE`, `row * SIZE`)
- `Engine::drawHUD(sf::RenderWindow&, const sf::Font&)` – renders the statistics panel
  to the right of the grid

## Colour Mapping (mirrors C# `Draw` methods)
| Cell Type | Colour |
|-----------|--------|
| Empty     | LightGray `(211, 211, 211)` |
| Wall      | Black `(0, 0, 0)` |
| Player    | Red `(255, 0, 0)` |
| Stair     | SandyBrown `(244, 164, 96)` |
| GoldBar   | Yellow `(255, 255, 0)` |
| Teleport  | Blue `(0, 0, 255)` |

## HUD Panel
Located at `x = gridWidth * Cell::SIZE + 10` (right of the grid), the panel shows:
- Gold collected / total
- Teleports remaining
- Steps taken
- Elapsed time (mm:ss)
- Control reference
- Last action feedback text

## Font
Uses `LiberationMono-Regular.ttf` (bundled with Ubuntu), with a fallback to
`LiberationSans-Regular.ttf`.
