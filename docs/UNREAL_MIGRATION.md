# Unreal Engine Migration — Initial Foundation

**Branch:** `production/unreal-engine-foundation`  
**Baseline:** Unreal Engine 5.9  
**Status:** project scaffold committed for review; engine compilation and in-editor traversal are pending.

## Why 5.9

Epic published Unreal Engine 5.9 on 10 December 2026. It is the current release selected for this migration branch. This is a version baseline, not proof that the game has been built against it.

## Scope of this increment

- Native C++ Unreal project descriptor and game/editor targets.
- Third-person character with keyboard movement, mouse camera control and jump.
- Default game mode.
- Greybox actor based on the repository's `world/initial-wing.json` dimensions.
- Two floor elevations, upper east gallery opening, and 29-step stair geometry.
- Editor Python script to create the initial level and place the blockout, PlayerStart and basic lights.
- Structural project validation script.

## Geometry conversion

The source graph uses metres. Unreal uses centimetres. The blockout converts each metre to 100 Unreal Units. The ground floor is at Z=0 cm and the upper gallery at Z=500 cm. The stair uses 29 risers over 500 cm, matching the existing graph's nominal values.

These values remain a provisional blockout contract. They are not a validated architectural survey.

## Reproducible setup

1. Install Unreal Engine 5.9 and its supported C++ build toolchain.
2. Open `Unreal/SinoMudoUE5/SinoMudo.uproject` and allow project files to regenerate.
3. Compile the Editor target.
4. In the editor, run `Scripts/create_initial_wing.py` using the Python scripting tools.
5. Save and open `/Game/Maps/L_SinoMudo_InitialWing`.
6. Press Play and test movement, camera, collision, stairs, upper-floor opening and route continuity.
7. Record editor version, build output, test machine specs, screenshots and a short traversal capture.

The level-generation script refuses to overwrite an existing level. It must be run only after the C++ module compiles.

## Acceptance gate

Do not mark the Unreal migration as playable until:
- the project opens and compiles in the declared UE version;
- the generated map saves and reopens;
- a player can move from the entrance to the upper gallery and return;
- the stair collision and landing are stable;
- the stairwell opening remains open;
- no required route is blocked by the shell;
- a repeatable playtest and video evidence are attached.

## Known limitations

No packaged executable, compiled build, binary map, final assets, internal room partitions, door systems, navigation mesh, save system or combat system is included in this increment. No Unreal Editor or compiler was available to the repository automation session, so no compile or gameplay result is claimed.
