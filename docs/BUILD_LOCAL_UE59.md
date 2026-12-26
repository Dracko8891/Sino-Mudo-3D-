# Build and validation locally — Unreal Engine 5.9

This procedure builds only on the Windows development machine that has the licensed Unreal Engine 5.9 installation. GitHub Actions and Kaggle must not compile Unreal Engine.

## 1. Verify the checkout

Open PowerShell at the repository root and confirm the intended branch:

```powershell
git status --short
git branch --show-current
git log -1 --oneline
```

Expected branch: production/unreal-engine-foundation. Keep PR #23 in Draft; do not merge while this validation is pending.

## 2. Verify the installed engine and dry-run

Adjust paths only if the installation differs:

```powershell
$ProjectRoot = 'D:\Sino-Mudo\Unreal\SinoMudoUE5'
$EngineRoot = 'C:\Users\fixce\Epic Games\UE_5.9'

Set-Location $ProjectRoot
Test-Path (Join-Path $EngineRoot 'Engine\Build\BatchFiles\Build.bat')
Test-Path '.\SinoMudo.uproject'

.\Scripts\build_windows.ps1 -EngineRoot $EngineRoot -Target Editor -Configuration Development -DryRun
```

The helper checks Engine Build.version and refuses versions other than 5.9. Dry-run prints the target and command without launching a compiler.

## 3. Compile the Editor target

```powershell
.\Scripts\build_windows.ps1 -EngineRoot $EngineRoot -Target Editor -Configuration Development
if ($LASTEXITCODE -ne 0) { throw "UE 5.9 Editor build failed." }
```

The helper records a timestamped log in Saved\BuildLogs. It does not clean or delete project files. Review the log and resolve UHT/C++ errors before opening the map.

To build and open the Editor in one step:

```powershell
.\Scripts\build_windows.ps1 -EngineRoot $EngineRoot -Target Editor -Configuration Development -OpenEditor
```

## 4. Generate and inspect the initial level

1. Open SinoMudo.uproject in Unreal Editor 5.9.
2. Enable Python Editor Script Plugin and Editor Scripting Utilities if the project asks for them.
3. Use the Editor's Python script execution command to run Scripts/create_initial_wing.py.
4. Open /Game/Maps/L_SinoMudo_InitialWing.
5. Confirm the player start, stairs, upper gallery, chapel mechanism, gate, resonance marker and checkpoint.
6. Add/verify NavMeshBoundsVolume over all walkable areas used by sensory enemies; press P to inspect navigation coverage.
7. Place Cull Distance Volumes only around decorative static meshes. Never cull gates, puzzle targets, navigation bounds, checkpoint actors, doors, room portals or interactables.
8. Assign the acoustic material profile to each acoustic prop: BasaltAbsorptive, SlateConductive or AgedCopper. Set the intended frequency and tolerance per puzzle instance.
9. Assign optional resonance and threat-loop sound assets. ThreatLoopSound must reference a looping sound asset.

The Foundry wing JSON is a progression/content contract only. It does not yet create Foundry room geometry or gates in the Unreal map.

## 5. Run Python and source-contract tests

From the repository root, using Python 3.12:

```powershell
python --version
python -m unittest discover -s tests -p "test_*.py" -v
```

These tests validate source structure and data contracts. They do not compile C++, execute the Editor, validate navigation or measure frame rate.

## 6. Local gameplay acceptance

- Walk the full initial-wing route and test stairs/landings with the player capsule.
- Acquire Echo Pulse from the chapel mechanism; emit it near slate/copper mechanisms and verify the expected frequency response.
- Verify basalt attenuates stimuli and does not activate a resonance mechanism.
- Walk and emit Echo Pulse near sensory enemies; verify they investigate/pursue the last heard location without visual detection.
- Test enemy defeated-state persistence through a checkpoint save and reload.
- Test a schema-2 checkpoint if one exists, then save a schema-3 checkpoint and confirm the new field is persisted.
- Test gates, shortcuts and checkpoints after reload.
- Confirm optional audio assets are assigned and that threat-loop volume/pitch responds to proximity.

## 7. Profile performance before claiming FPS gains

Run the same camera path and record baseline and optimized runs:

```text
stat unit
stat gpu
stat streaming
profilegpu
```

Record median and p95 frame time, Game Thread, Render Thread, GPU time, memory and streaming behavior. The renderer defaults disable Lumen GI/reflections and Virtual Shadow Maps, use conventional shadows, select TSR and reduce view distance/fog. These are performance-oriented defaults, not proof of an FPS target.

## 8. Known validation boundaries

- No Unreal compile or Editor session has been run in CI/Kaggle.
- Cull Distance Volumes still require placement and visual review in the actual level.
- The acoustic model is a gameplay approximation, not a wave-equation solver or measured material characterization.
- The Foundry wing is not yet generated geometry.
- Audio cues require authored assets; no synthetic sound files are included.
- The sensory enemy uses a C++ state machine and AAIController path requests, not a Behavior Tree/Blackboard asset.
- Do not mark PR #23 ready or merge until local UE 5.9 build, map generation, navigation, save/restore and gameplay checks are recorded.
