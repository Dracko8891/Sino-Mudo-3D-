# Technical Architecture — Sino Mudo 3D

## Engine

The native project scaffold targets Unreal Engine 5.9 on branch `production/unreal-engine-foundation`. The scaffold includes a C++ runtime module, third-person character, default game mode and a greybox actor. It has not yet been compiled or opened in Unreal Editor. Validate the exact engine installation, C++ toolchain, hardware target, licensing terms and plugin availability before production commitment.

The browser prototype remains a separate diagnostic/reference implementation. It is not the runtime foundation of the Unreal game.

## Proposed runtime modules

- Character: movement, camera, interaction and traversal.
- Combat: actions, combo state, hit detection, damage and status.
- Abilities: unlocks, costs, cooldowns and traversal permissions.
- Inventory: items, equipment, stack rules and persistence.
- Enemies: perception, state machines, navigation and encounters.
- World: rooms, doors, gates, elevators, shortcuts and world state.
- Map: discovered areas, floor/elevation data and route graph.
- Save: versioned save data and safe restore points.
- UI: HUD, inventory, map, settings and accessibility.
- Audio: music, ambience, dialogue and gameplay feedback.
- QA/Telemetry: development diagnostics and reproducible test data.

## Castle data model

Represent room connectivity as explicit data, not hard-coded assumptions scattered across level scripts.

A room record should include room_id, region_id, floor_id, bounds, entrances, connections, required_flags, streaming_group and validation_state.

A connection record should include connection_id, from_room, to_room, type, directionality, access_rule, world_transform and navigation_validation.

The authoritative graph should be testable independently from the visual map. The first Unreal greybox converts source metres to Unreal centimetres (100 UU per metre); the existing JSON remains the authoritative provisional source.

## Combat architecture

Use data-driven action definitions where practical. Each action should define startup, active and recovery windows; input requirements and combo transitions; resource cost; hit detection configuration; damage and stagger parameters; defensive interaction rules; animation and audio references; and cancellation rules.

Avoid coupling all gameplay behavior to one monolithic player blueprint. Separate action data, gameplay state and presentation.

## Save data

Use versioned save structures. Persist player progression, inventory, equipment, discovered rooms, opened shortcuts, defeated bosses and relevant world flags. Include migration strategy before changing save schemas.

## Performance

Profile early on representative hardware. Track frame time, memory, shader compilation, draw calls, animation cost, collision cost and streaming hitches. Large castle interiors need deliberate visibility and streaming boundaries.

## Source control

Keep source assets and project files organized. Do not commit generated caches or large derived build folders. Use Git LFS for appropriate large binary assets after reviewing storage limits. Use feature branches for risky changes. Require review and QA evidence for main-branch merges. Keep secrets, credentials and personal data out of the repository.

## Testing strategy

Unit tests for data rules and progression logic; functional tests for doors, gates, inventory and save/load; traversal tests for room connections and floor changes; gameplay tests for state transitions and hit registration; performance tests on representative rooms; manual playtests for camera, readability, difficulty and atmosphere.

## Technical risks

Overlarge castle scope before a validated blockout; confusing map topology with real geometry; camera obstruction in tight interiors; inconsistent movement on stairs and slopes; save incompatibility; asset size and streaming performance; complexity exceeding animation and QA capacity.

## Definition of done

A system is done only when code, data, presentation, documentation and tests agree; known limitations are disclosed; and the target build passes its acceptance criteria.
