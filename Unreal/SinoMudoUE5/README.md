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
- E: interact with the chapel mechanism, checkpoints, revealed markers and gates.
- Q: activate Pulso de Eco after acquiring it; nearby hidden markers are revealed for seven seconds.
- R: manually restore the last valid checkpoint.
- HUD: displays contextual interaction prompts and temporary save/recovery/ability feedback.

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
- Player camera trace on E and a reusable locked/openable gate actor with hinge pivot; the east gallery gate checks the saved `echo_pulse` ability.
- Player progression component for ability, mechanism, shortcut and discovered-area IDs.
- Chapel resonance mechanism grants `echo_pulse` once and records its mechanism ID.
- Q-key Pulso de Eco reveals undiscovered markers within 18 m for seven seconds; E records the marker area in progression.
- Initial level generator places the chapel mechanism, upper east ability gate and a hidden discovery marker in the west gallery.
- Versioned SaveGame payload with primary/backup slots, collision-aware fallback recovery, automatic BeginPlay restore and R-key manual retry.
- In-world checkpoint actor and editor generator placement in the west library.
- Native HUD feedback for successful/failed save and recovery.
- Procedural animation preview on the primitive character proxy (idle, walk/run swing, airborne pose and interaction reach).
- Data contract for the first-wing ability, mechanism, gate, resonance marker, shortcut and discovery IDs.
- Machine-readable visual identity and animation manifests under art/.
- Runtime adaptive graphics subsystem: Low/Balanced/High tiers, frame-time sampling, hysteresis and resolution/effect scaling.
- Contextual interaction prompt trace throttled to 10 Hz instead of tracing every rendered frame.
- Structural validator and source-contract tests.

## Acoustic, sensory AI and adaptive audio

- Event-driven acoustic source/listener components emit footsteps, Echo Pulse and mechanism stimuli. Material transmission coefficients distinguish absorptive basalt from conductive slate and aged copper; mechanisms can activate on frequency match.
- Sensory enemies use acoustic events only, AAIController path requests, patrol/investigate/alert/pursue/return states and near/far tick intervals. Defeated enemy IDs are stored in checkpoint schema v3; schema v2 remains readable.
- Optional material resonance and enemy threat-loop sounds are configurable. Echo Pulse uses a lightweight HUD wave-ring cue.
- The Foundry wing expansion is currently a validated design/progression graph, not generated Unreal geometry.

## Runtime performance scaling

See [docs/PERFORMANCE_ARCHITECTURE.md](../../docs/PERFORMANCE_ARCHITECTURE.md) for the adaptive Low/Balanced/High controller, frame-time thresholds, protected gameplay invariants, profiling commands and content-side optimization requirements.

The controller is implemented in C++ source but still requires a local UE 5.9 compile and runtime profiling. Its starting values are provisional; no FPS gain is claimed before measurement.

## Local UE 5.9 build guide

See [BUILD_LOCAL_UE59.md](../../../docs/BUILD_LOCAL_UE59.md) for dry-run, Editor compilation, level generation, local tests and gameplay/performance acceptance.

## Validation status

GitHub Actions run #182 passed on source commit `66f042524eaef9ebaa414dd4e08ddf60bca5da9d`. Run #183 passed on the prior PR head `dcd4b54265c1ca693e320090a54751fdbe8e0d69`, and run #184 passed on PR head `060f200a0ec1005b5fe0a9cef42d33582ebbab36`. Both completed the prototype JavaScript syntax, castle graph, Unreal project structure and Unreal source-contract checks. These are repository/static checks, not an Unreal C++ build or Editor runtime test. Evidence: [run #182](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51984599132), [run #183](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51994636059) and [run #184](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51994961984).

Latest repository/static contract evidence: Actions run #52003326058 passed on commit 5c4f8ac73d2ae7600c676eed1ff901d426a15e38. All repository checks are static/source validation only. Unreal Editor compilation, level generation, collision traversal, save/restore runtime behavior and packaged build are not yet verified. Do not call this a playable build until the UE 5.9 editor build and traversal/save recovery checks pass.

## Known limitations

- Greybox only, not finished architecture.
- Player proxy has no skeletal animation.
- Internal partitions, railings, final materials, navigation mesh, final character mesh/rig and skeletal animation assets are not implemented.
- HUD and interaction prompts are native Canvas text and remain visually provisional; the resonance ability is a source-level prototype, not a final VFX/audio implementation.
- Checkpoint actor is placed by the level-generation script; Editor instantiation and save/restore remain unverified.
- Resonance actor placement coordinates are provisional and require in-editor review; shortcut geometry remains pending.
- Stair alignment is source-tested but still requires player-capsule traversal validation in-editor.
- The blockout uses engine BasicShapes meshes; no third-party assets are embedded.


## Combat prototype — optional Arsenal Warden

The initial-wing generator places one non-graphic training Warden in the east Arsenal. This is a source-level prototype, not a balanced or playtested encounter.

Controls:
- Left Mouse Button: light attack chain (three repeated input steps).
- Right Mouse Button: heavy attack.
- Left Shift: directional dodge with a short, bounded invulnerability window.
- Existing movement, E interaction, Q Echo Pulse and R checkpoint recovery remain unchanged.

The player and Warden use `USinoMudoCombatComponent` for health, duplicate-hit rejection and timed invulnerability. The Warden uses a small deterministic state machine: observing, approaching, telegraphing, recovering and defeated. Its close-range strike has an explicit telegraph window so the player can dodge.

Limitations:
- Warden movement is direct and collision-swept; it does not use NavMesh pathfinding and can stall behind geometry.
- There is no animation montage, hit reaction, lock-on, health bar, audio cue or final enemy art yet.
- Damage and timings are initial tuning values, not measured balance.
- The generator remains non-destructive and refuses to overwrite an existing level.
- C++ compilation and runtime behavior still require local Unreal Engine 5.9 validation.
