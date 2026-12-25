# Sino Mudo — Unreal Engine 5.9 Foundation

This folder contains the first native Unreal project scaffold. It does not replace the browser prototype or the authoritative castle data.

## Baseline

- Engine association: Unreal Engine 5.9.
- Project type: C++ third-person game.
- Input: legacy keyboard-and-mouse mappings.
- World: generated greybox actor based on the initial-wing room graph.
- Scale: 1 Unreal Unit = 1 cm; source coordinates are metres.
- No marketplace, paid, external, or unlicensed assets are required.

## Controls

- W / A / S / D: move.
- Mouse: camera.
- Space: jump.
- E: interact with a gate, checkpoint or another actor implementing the interaction interface.
- R: manually restore the last valid checkpoint.
- HUD: displays temporary save/recovery status messages.

## First editor setup

1. Open SinoMudo.uproject.
2. Allow Unreal to generate project files and compile the SinoMudo module.
3. Run Scripts/create_initial_wing.py with the Unreal Python scripting tools.
4. Confirm the generated level at /Game/Maps/L_SinoMudo_InitialWing.
5. Confirm the blockout actor and PlayerStart exist.
6. Press Play and validate both floor traversal and stair collision.

The generation script refuses to overwrite an existing level.

## Windows build helper

From PowerShell, clone the project branch first (if it is not already on disk), then enter the Unreal project folder:

```powershell
git clone --branch production/unreal-engine-foundation https://github.com/Dracko8891/Sino-Mudo-3D-.git "D:\Sino-Mudo"
Set-Location "D:\Sino-Mudo\Unreal\SinoMudoUE5"
```

If the repository is already cloned, use its actual folder path instead of cloning again.

Run the dry-run first:

```powershell
Set-Location "D:\Sino-Mudo\Unreal\SinoMudoUE5"
.\Scripts\build_windows.ps1 -EngineRoot "D:\Epic Games\UE_5.9" -DryRun
```

If the displayed target and project paths are correct, run the actual Editor build:

```powershell
.\Scripts\build_windows.ps1 -EngineRoot "D:\Epic Games\UE_5.9" -OpenEditor
```

The helper checks that the selected engine is exactly 5.9, writes a timestamped log under Saved/BuildLogs, and returns the build process exit code. It does not clean or delete project files.

## Current implementation

- Native C++ third-person character with follow camera, keyboard movement, mouse look and jump.
- Static primitive player proxy (body, head, arms and legs) for visibility before animation assets are selected. Proxy parts add no collision.
- Greybox actor with floor plates, upper gallery opening, outer shell and 29-step stair.
- Explicit upper stair landing aligned to the world-graph portal; the remaining stairwell opening stays open.
- Default game mode.
- Reusable C++ interaction interface with contextual prompt contract.
- Player camera trace on E and a reusable locked/openable gate actor with hinge pivot.
- Player progression component for ability, mechanism, shortcut and discovered-area IDs.
- Versioned SaveGame payload with primary/backup slots, collision-aware fallback recovery, automatic BeginPlay restore and R-key manual retry.
- In-world checkpoint actor and editor generator placement in the west library.
- Native HUD feedback for successful/failed save and recovery.
- Procedural animation preview on the primitive character proxy (idle, walk/run swing, airborne pose and interaction reach).
- Data contract for the first-wing ability, mechanism, gate, shortcut and discovery IDs.
- Machine-readable visual identity and animation manifests under art/.
- Structural validator and source-contract tests.

## Validation status

GitHub Actions has passed earlier source-validation revisions on PR #23. The newest checkpoint and character changes still require their own CI result.

All repository checks are static/source validation only. Unreal Editor compilation, level generation, collision traversal, save/restore runtime behavior and packaged build are not yet verified. Do not call this a playable build until the UE 5.9 editor build and traversal/save recovery checks pass.

## Known limitations

- Greybox only, not finished architecture.
- Player proxy has no skeletal animation.
- Internal partitions, railings, final materials, placed gate instances, navigation mesh, final character mesh/rig and skeletal animation assets are not implemented.
- Interaction prompt UI, HUD save confirmation, ability-based gate unlocking, resonance pulse and room-discovery triggers are not implemented.
- Checkpoint actor is placed by the level-generation script; Editor instantiation and save/restore remain unverified.
- Progression IDs are data-defined; ability activation and resonance mechanism behavior remain pending.
- Stair alignment is source-tested but still requires player-capsule traversal validation in-editor.
- The blockout uses engine BasicShapes meshes; no third-party assets are embedded.
