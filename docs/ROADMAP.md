# Production Roadmap — Sino Mudo 3D

## Phase 0 — Foundation
- [x] Establish project codename and repository.
- [x] Record product pillars and IP boundaries.
- [x] Define initial castle architecture principles.
- [x] Define provisional technical direction.
- [ ] Confirm target platform and minimum hardware.
- [x] Select Unreal Engine 5.9 baseline and C++ project template.
- [x] Create isolated Unreal project scaffold and initial greybox actor source.
- [x] Analyze interconnected-castle reference patterns and define original first-slice progression.
- [x] Research toolchain, engine architecture and asset-license controls.
- [ ] Compile the Unreal Editor target and generate the first map.

**Exit gate:** a reproducible Unreal project opens and compiles on the declared toolchain.

## Phase 1 — Castle blockout
- [x] Convert the existing two-floor room graph into an initial Unreal greybox actor.
- [x] Preserve the documented upper-east stairwell opening in the generated floor plates.
- [x] Add 29 provisional stair risers to the greybox source.
- [ ] Generate and save the Unreal level in Editor.
- [ ] Add one validated loop, shortcut and gated route.
- [ ] Validate collision, navigation, camera and vertical clearance in-editor.
- [ ] Record a short traversal playtest.

**Exit gate:** tester can navigate the wing and understand its spatial layout without broken connections.

## Phase 2 — Player foundation
- [x] Implement initial third-person movement and follow camera in C++.
- [ ] Compile and validate movement and camera in Unreal Editor.
- [ ] Validate stairs, slopes and doorway traversal.
- [x] Add base interaction interface, E-key camera trace and reusable gate actor source (Editor compile and UI feedback pending).
- [x] Add progression-state component, versioned SaveGame subsystem and in-world checkpoint actor source (compile/runtime verification pending).

**Exit gate:** stable traversal in the blockout.

## Phase 3 — Gameplay vertical slice
- [x] Define a small, original gameplay encounter concept (Vigia Oco; implementation pending).
- [ ] Implement readable action and response states.
- [ ] Implement one enemy with readable telegraphs.
- [ ] Add gameplay feedback and accessibility options.
- [ ] Complete QA and tuning report.

**Exit gate:** gameplay is responsive, readable and repeatable.

## Phase 4 — RPG loop
- [ ] Inventory and equipment.
- [ ] One key item or ability unlock.
- [ ] One route that changes after the unlock (IDs/spec defined; portal geometry pending).
- [x] Add persistence data contract and checkpoint save/restore subsystem source (runtime validation pending).
- [ ] UI and usability tests.

**Exit gate:** the player experiences a complete explore → acquire → unlock loop.

## Phase 5 — Vertical slice review
- [ ] Art direction pass.
- [ ] Lighting and audio pass.
- [ ] Performance profiling.
- [ ] Accessibility review.
- [ ] Regression test.
- [ ] Owner acceptance review.

**Exit gate:** written acceptance based on a reproducible build and QA evidence.

## Scope control

Do not expand to the entire castle, full narrative, large enemy roster or cinematic production until the vertical slice passes. Any scope expansion requires an impact assessment.
