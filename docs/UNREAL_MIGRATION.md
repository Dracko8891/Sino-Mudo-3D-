# Unreal Engine Migration — Initial Foundation

**Branch:** production/unreal-engine-foundation  
**Baseline:** Unreal Engine 5.9  
**Status:** source foundation updated; Unreal compilation and in-editor traversal are pending.

## Scope of this increment

- Native C++ Unreal project descriptor and game/editor targets.
- Third-person character with keyboard movement, mouse camera control and jump.
- Static primitive player proxy to make the controller visible before animation assets are selected.
- Default game mode and greybox actor based on world/initial-wing.json.
- Two floor elevations, upper east gallery opening, 29-step stair geometry and explicit upper landing.
- Editor Python script to create the initial level and place the blockout, PlayerStart and basic lights.
- Structural project validator and source-contract tests.
- Pull-request CI for prototype syntax, castle graph invariants and Unreal source contracts.

## Geometry conversion

The source graph uses metres. Unreal uses centimetres. The ground floor is at Z=0 cm and the upper gallery at Z=500 cm. The stair uses 29 risers over 500 cm, matching the graph's nominal values.

The final tread center is aligned to the graph portal at Y=-1.05 m. A landing plate spans the south edge of the opening to the upper tread edge; the remaining stairwell opening stays unfilled. Automated source-contract tests check riser count, total rise, portal alignment and landing bounds.

These values remain provisional. They are not a validated architectural survey or proof of physical traversal.

## Automated validation

The GitHub Actions workflow passed for PR #23 and ran:
- prototype JavaScript syntax check;
- castle graph validation;
- Python source-contract tests for stair dimensions, portal alignment, upper landing bounds and visible player proxy components.

This workflow does not compile Unreal C++ and does not create or run a map asset.

## Reproducible setup

1. Install Unreal Engine 5.9 and its supported C++ build toolchain.
2. Open Unreal/SinoMudoUE5/SinoMudo.uproject and allow project files to regenerate.
3. Compile the Editor target.
4. Run Scripts/create_initial_wing.py using the Python scripting tools.
5. Save and open /Game/Maps/L_SinoMudo_InitialWing.
6. Press Play and test movement, camera, collision, stairs, upper-floor opening and route continuity.
7. Record editor version, build output, test machine specs, screenshots and a short traversal capture.

The level-generation script refuses to overwrite an existing level. Run it only after the C++ module compiles.

## Acceptance gate

Do not mark the Unreal migration as playable until:
- the project opens and compiles in the declared UE version;
- the generated map saves and reopens;
- a player can move from the entrance to the upper gallery and return;
- stair collision and landing are stable;
- the stairwell opening remains open;
- no required route is blocked by the shell;
- a repeatable playtest and video evidence are attached.

## Known limitations

No packaged executable, compiled build, binary map, final assets, internal room partitions, door systems, navigation mesh, save system or combat system is included. The proxy character is unanimated. No Unreal Editor or compiler was available to the repository automation session, so no compile or gameplay result is claimed.
