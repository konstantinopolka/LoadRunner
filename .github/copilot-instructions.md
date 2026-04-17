# LoadRunner Workspace Instructions And Contributor Guide

This file is both:

- workspace-level guidance for coding agents, and
- a concise onboarding guide for contributors.

## Project Overview

LoadRunner is a grid-based WinForms game where the player moves around a generated map, collects gold bars, uses teleports, and can dig temporary pits.

- Target framework: .NET Framework 4.8
- App type: Windows Forms desktop app
- Solution: [LB3.sln](../LB3.sln)
- Project: [LB3.csproj](../LB3.csproj)

## Repository Map

- Gameplay engine and domain model:
  - [Engine.cs](../Engine.cs): game loop state transitions, movement handling, scoring, teleport and pit actions
  - [Area.cs](../Area.cs): map generation, grid storage, player coordinates, item placement
  - [Cells.cs](../Cells.cs): `Cell` hierarchy and rendering/behavior by cell type
- UI:
  - [MainForm.cs](../MainForm.cs): main menu, key input, render loop integration
  - [FormRules.cs](../FormRules.cs): rules dialog form
- Startup:
  - [Program.cs](../Program.cs): WinForms entry point
- Build/run helpers:
  - [scripts/build.ps1](../scripts/build.ps1)
  - [scripts/run.ps1](../scripts/run.ps1)
  - [scripts/build-wsl.sh](../scripts/build-wsl.sh)

## Architecture And Boundaries

- Keep UI responsibilities in WinForms classes (`MainForm`, `FormRules`): event wiring, menu behavior, paint lifecycle.
- Keep gameplay/state logic in domain classes (`Engine`, `Area`, `Cell` subclasses).
- `MainForm` should dispatch input and rendering to `Engine`, not implement movement rules directly.
- Extend cell behavior through `Cell` subclasses (polymorphism) rather than adding type-switch logic in `Engine`.

## Build And Run

Preferred workflow is via repository scripts from the repo root.

### Windows

```powershell
./scripts/build.ps1 -Configuration Debug
./scripts/run.ps1 -Configuration Debug
```

Optional build modes:

```powershell
./scripts/build.ps1 -Configuration Release
./scripts/build.ps1 -Configuration Debug -UseDotNet
```

Direct tool usage (if needed):

- `msbuild LB3.sln /p:Configuration=Debug`
- `dotnet build LB3.sln -c Debug`

If you hit `MSB3644`, install the .NET Framework 4.8 Developer Pack:

- https://dotnet.microsoft.com/en-us/download/dotnet-framework/net48

You can also run with Visual Studio (F5, Debug configuration).

### WSL/Linux Status

```bash
bash ./scripts/build-wsl.sh Debug
```

WSL/Linux currently supports build probing only. Native runtime for the WinForms GUI is not supported.
For migration direction and constraints, see [docs/cli-linux-migration.md](../docs/cli-linux-migration.md).

## Gameplay Implementation Summary

- `Engine.HandleInput` processes movement (`W/A/S/D`), pit actions (`Z/X`), and teleport use (space).
- `Area` generates the map in phases (empties, walls, stairs, player, gold bars, teleports).
- Falling behavior and collision outcomes are resolved in `Engine` after each action.
- Win condition: collected all configured gold bars.
- Lose condition: player reaches the bottom row.

## Contribution Guidelines

- Follow C# conventions in [.github/instructions/loadrunner-csharp.instructions.md](instructions/loadrunner-csharp.instructions.md).
- Keep one top-level type per file and keep naming consistent with repository conventions.
- Prefer short intent-focused comments; avoid line-by-line narration.
- When adding gameplay features, update domain classes first and keep UI changes minimal and focused on presentation/input.

## Validation Strategy

There are currently no automated tests in this repository. Validate changes manually by running the app and checking behavior.

Recommended manual checks after gameplay changes:

- Game starts and map renders correctly.
- Movement and collision behavior still match expectations.
- Gold bar pickup and teleport counters update correctly.
- Pit placement behavior (`Z`/`X`) works and resets prior pit state.
- Win/lose flow still exits active play as expected.

## Known Constraints

- Project remains on .NET Framework 4.8 and WinForms.
- Linux migration is documented but not implemented as the primary runtime path yet.
- Build success can depend on local Visual Studio Build Tools / reference assemblies availability.
