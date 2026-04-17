# CLI And Linux Migration Guide

## 1) Run From CLI On Windows

From repository root:

```powershell
# Preferred (uses MSBuild)
./scripts/build.ps1 -Configuration Debug
./scripts/run.ps1 -Configuration Debug
```

Alternative build toolchain:

```powershell
# Uses dotnet CLI instead of msbuild
./scripts/build.ps1 -Configuration Debug -UseDotNet
```

If build fails with `MSB3644`, install .NET Framework 4.8 Developer Pack:

- https://dotnet.microsoft.com/en-us/download/dotnet-framework/net48

## 2) What Works In WSL Ubuntu Today

From repository root inside WSL:

```bash
bash ./scripts/build-wsl.sh Debug
```

This can only validate compilation attempts.
Running WinForms GUI in Linux/WSL is not supported in a stable way for this project.

## 3) Start Linux Migration (Implementation Plan)

Goal: preserve game logic and replace Windows-only UI.

1. Keep gameplay/domain code as migration baseline:
   - `Engine.cs`
   - `Area.cs`
   - `Cells.cs`
2. Replace WinForms UI (`MainForm.cs`, `FormRules.cs`) with cross-platform UI (recommended: Avalonia).
3. Convert to SDK-style modern .NET project (`net8.0`) and separate UI from domain logic.
4. Add automated checks (at least build checks on Windows + Linux).

## 4) Suggested Next Implementation Milestone

- Create `LoadRunner.Core` class library for domain logic only.
- Remove direct `System.Windows.Forms` dependencies from engine API.
- Keep current WinForms app as a temporary host while new cross-platform host is developed.
