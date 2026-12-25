# Sino Mudo — Unreal Engine 5.9 Foundation

This folder is the first native Unreal project scaffold for the game. It replaces neither the existing browser prototype nor the authoritative castle data; it starts the engine migration on an isolated branch.

## Baseline

- Engine association: Unreal Engine 5.9.
- Project type: C++ third-person game.
- Input: legacy axis/action mappings for a minimal keyboard-and-mouse baseline.
- World: generated greybox actor based on the existing initial-wing room graph.
- Scale: 1 Unreal Unit = 1 cm; source castle coordinates are metres and are converted at the blockout boundary.
- No marketplace, paid, external, or unlicensed assets are required.

## Controls

- W / A / S / D: move.
- Mouse: camera.
- Space: jump.
- Escape: release/restore focus according to the editor or standalone window.

## First editor setup

1. Install Unreal Engine 5.9 and the matching C++ toolchain for Windows.
2. Open `SinoMudo.uproject`.
3. Allow Unreal to generate project files and compile the `SinoMudo` module.
4. Create a level at `Content/Maps/L_SinoMudo_InitialWing`.
5. Place one `SinoMudoBlockout` actor at world origin.
6. Place a `PlayerStart` at approximately X=0, Y=900, Z=100 cm, facing toward negative Y.
7. Add a Directional Light and Sky Light, then save the level.
8. Press Play and validate both floor traversal and stair collision.

The project configuration points to the intended level path. The level asset is editor-generated and is not committed as a binary placeholder.

## Current implementation

- Native C++ third-person character with follow camera.
- Keyboard movement, mouse look and jump.
- Character movement tuned for the initial stair riser height.
- C++ greybox actor with room floor plates, upper gallery plates, preserved stairwell opening, outer shell and 29-step stair.
- Default game mode.

## Validation status

**Not yet compiled or run.** This repository-writing environment does not contain Unreal Editor, UnrealBuildTool, Windows toolchain, or a packaged game runtime. The scaffold must pass an actual UE 5.9 editor build and traversal test before it can be called playable.

## Known blockout limitations

- This is a navigable greybox shell, not finished architecture.
- Internal room partitions, railings, materials, lighting, doors, navigation mesh and art are not yet implemented.
- The current stairwell is a first-pass geometric interpretation of the JSON opening. QA must validate player clearance, landing alignment and upper-floor collision in-editor.
- The blockout actor uses the engine BasicShapes cube; no third-party assets are embedded.
