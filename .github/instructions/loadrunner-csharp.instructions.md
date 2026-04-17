---
description: "Use when writing or modifying C# game logic and WinForms UI in LoadRunner. Applies repository C# conventions with both mandatory and preference-level rules."
name: "LoadRunner C# Conventions"
applyTo: "**/*.cs"
---

# LoadRunner C# Conventions

## Mandatory

- Keep one top-level type per file and use PascalCase type names that match the filename.
- Use PascalCase for methods and public properties.
- Use camelCase for private fields without underscore prefixes.
- Use constructor chaining (`: this(...)`) when adding overloads.
- Use C# pattern checks (`is`) in gameplay decisions where a runtime type check is required.
- Keep comments short and focused on intent (why), not line-by-line narration (what).
- Keep UI/event handling separate from engine/domain rules; game state and movement logic belong in engine/domain classes.

## Preferred

- Prefer property validation logic in setters when state transitions are constrained.
- Prefer polymorphism for cell behavior by extending `Cell` and overriding behavior instead of spreading type-switch logic.
- In WinForms classes, keep UI initialization in form setup and keep game loop/event logic in dedicated handlers.
