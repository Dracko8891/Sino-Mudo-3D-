# Production Roadmap — Sino Mudo 3D

Engine baseline: Unreal Engine 5.9
Active branch: production/unreal-engine-foundation
PR policy: #23 remains Draft and unmerged until local Editor validation and review gates pass.

## Phase 0 — Project foundation
- [x] Project charter, original-IP boundary and technical direction.
- [x] Unreal 5.9 C++ project scaffold and editor scripts.
- [x] Initial castle graph and automated graph validator.
- [ ] Lock target platform and minimum hardware.
- [ ] Compile the Unreal Editor target on the declared Windows toolchain.
Exit gate: reproducible Editor compile and project open.

## Phase 1 — Initial castle blockout
- [x] Two-floor room graph and initial greybox actor source.
- [x] 29 provisional stair risers and upper-floor opening.
- [x] Initial-wing generator source with PlayerStart, checkpoint, resonance mechanism, gate, marker and optional training enemy.
- [ ] Generate and save the initial map in UE 5.9.
- [ ] Validate room dimensions, stair collision, camera clearance and vertical navigation.
- [ ] Replace provisional placements with measured in-editor positions.
- [ ] Verify one physical return loop and shortcut.
Exit gate: repeatable traversal of the initial wing in PIE.

## Phase 2 — Player and persistence foundation
- [x] Third-person movement, camera and interaction source.
- [x] Progression IDs, checkpoint actor and versioned SaveGame source.
- [x] Primary/backup save and recovery path source.
- [x] Forms, familiars, stats, inventory, equipment and spell-input source.
- [ ] UE 5.9 compile, PIE input test and save/reload test.
- [ ] Verify collision, stairs, slopes and gate interaction.
Exit gate: player can traverse, acquire an ability, open a route and preserve the state after reload.

## Phase 3 — Combat vertical slice
- [x] Reusable health/damage component source.
- [x] Player light/heavy attack and dodge source.
- [x] Training Warden with approach, telegraph, strike and recovery source.
- [x] Acoustic sensory enemy source and defeat persistence contract.
- [ ] Compile and run combat in PIE.
- [ ] Add attack animation windows, hit reactions, target feedback and audio cues.
- [ ] Record a repeatable encounter test and tune values from playtest evidence.
Exit gate: one encounter is readable, repeatable and accepted in a real build.

## Phase 4 — RPG progression
- [x] 31 campaign chapter records (00–30).
- [x] Relic, familiar, form, spell, equipment and map-completion data contracts.
- [x] Save schema includes RPG stats, equipment, forms, familiars, relics and room discovery.
- [ ] Import and validate DataTables in UE 5.9.
- [ ] Verify unlock/reward application in gameplay.
- [ ] Verify inventory UI and persistence in PIE.
Exit gate: explore → acquire → equip/unlock → save/reload works end to end.

## Phase 5 — Campaign zone and level flow
- [x] 31 campaign zones mapped to a unique map asset path.
- [x] Each zone has entry, traversal, mechanism, boss arena and exit/reward nodes.
- [x] Chapter prerequisites, optional flag, layer and reward IDs are preserved from campaign source.
- [x] 31 distinct puzzle briefs, traversal profiles, landmarks, return routes and boss-arena readability rules.
- [x] Non-destructive UE Editor generator source for 31 greybox maps, including room floors/walls, corridors, vertical transitions, PlayerStarts and puzzle/boss markers.
- [ ] Replace generic flow nodes with authored room graphs, dimensions, elevations and physical portals.
- [ ] Generate the first production zone map and validate it in Editor.
- [ ] Build remaining zones in batches only after the first zone template passes QA.
Exit gate: each production zone has a reachable room graph with validated physical connections.

## Phase 6 — Boss encounter data and runtime
- [x] 31 campaign boss IDs covered by a typed phase table source (62 phase rows).
- [x] Boss phase row struct derives from FTableRowBase.
- [x] Boss base loads per-boss phases, health thresholds, telegraph durations, attack IDs, weaknesses and drops from a DataTable.
- [x] Boss base broadcasts phase changes and telegraph completion events.
- [ ] Import DT_SinoMudo_BossPhases.csv as /Game/DataTables/CastleProgression/DT_SinoMudo_BossPhases.
- [ ] Assign the table and BossId to boss actors/Blueprints.
- [ ] Author distinct arena geometry, boss silhouettes, animation, VFX, audio and readable attack tells.
- [ ] Implement and playtest each boss-specific attack behavior; the shared base is not 31 finished bosses.
Exit gate: each boss has an authored arena, data, phase behavior and verified defeat/reward path.

## Phase 7 — Production art, animation and audio
- [x] Provisional OBJ/MTL environment and equipment assets plus icon source generation.
- [ ] Import and inspect meshes/materials in UE 5.9.
- [ ] Final protagonist skeletal mesh, rig and animation set.
- [ ] Original enemy/boss visual assets and animation sets.
- [ ] Original soundscape, accessibility controls and visual feedback.
- [ ] Asset provenance and license review for every external asset.
Exit gate: production-ready art/audio for the accepted vertical slice.

## Phase 8 — Optimization, accessibility and release QA
- [x] Adaptive scalability subsystem source and performance architecture contract.
- [ ] Profile CPU, GPU, memory, streaming and frame pacing in target hardware.
- [ ] Accessibility review for controls, camera, flashes, subtitles and feedback.
- [ ] Full regression pass across saves, combat, progression and map traversal.
- [ ] Package Windows build and run a clean-machine install test.
- [ ] Owner acceptance and release checklist.
Exit gate: reproducible packaged build with recorded test evidence.

## Current validation boundary
GitHub Actions validates source structure, data contracts, Python tests and prototype JavaScript. It does not compile Unreal C++, generate .umap/.uasset files, run PIE, validate collision or package the game. Those gates remain local UE 5.9 work. Do not count source contracts as playable content.
