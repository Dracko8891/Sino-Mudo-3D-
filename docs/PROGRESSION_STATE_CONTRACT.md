# Progression State and Gate Contract

**Status:** design contract and browser reference persistence implemented; production-engine persistence not implemented.

## Source of truth

- Physical room/connection identity: `world/initial-wing.json`.
- Exploration route and waypoints: `world/initial-wing-exploration.json`.
- Abilities, regions, gates, beats and world states: `world/exploration-progression.json`.

The progression graph may reference physical rooms or conceptual regions. A conceptual region must have `source_room_id: null` and `geometry_status: conceptual_only`. It must never be treated as a real room by the renderer, navigation system or save loader.

## Gate evaluation

For a gate (g), the access decision is:

[
open(g) = A(g) \land W(g) \land E(g)
]

where (A) means all required abilities are owned, (W) means all required world states match the active state, and (E) means the required world event has been recorded. Empty requirement lists evaluate to true.

Discovery, physical existence and access are independent:
- discovery controls what the player map reveals;
- physical existence controls whether a spatial connection is authored and built;
- access rules control whether the player may traverse that connection.

## Save contract

Persistent state must contain a schema version, stable checkpoint/region ID, discovered region IDs, ability IDs, active world-state ID, world-event IDs, unlocked shortcut IDs and completed progression-beat IDs. State transitions must be idempotent and validated before persistence.

## Required invariants

- All IDs referenced by gates and beats resolve.
- Exactly one world state is marked default.
- All regions are reachable in the design simulation from the entry region.
- Every ability acquisition region exists.
- Every physical link maps to an existing physical connection with matching endpoints.
- No conceptual region may claim approved coordinates or runtime geometry.
- Gate evaluation is pure and does not mutate persistent state.
- The full progression chain cannot dead-end or create an unavoidable softlock.

The current validator checks reference integrity and simulates the intended chain. It is a design-graph check, not a test of in-game SaveGame behavior.


## Versioned save-state contract

`schemas/save-state.schema.json` defines version 1 of the persistent progression payload. The committed `world/save-state-fixture.json` is a synthetic initial-state test fixture, not a player save.

The reference engine's `restoreState` rejects unsupported versions, unknown IDs, conceptual current regions, invalid world events/shortcuts and checkpoints outside `validated_runtime` regions. The browser reference now persists progression and session state through a versioned local Storage adapter. The store validates progression references and player/enemy numeric bounds before write and restore. It handles missing, corrupt, unsupported and invalid payloads plus storage API failures. It is not Unreal SaveGame, cloud synchronization, encryption, backup slots or a released-version migration system.


The restore validator also requires the current region to be present in the visited-region set and rejects any visited region still marked `conceptual_only`. The player cannot be restored into a conceptual area merely because an old or malformed save names it.


## Browser session persistence — reference implementation

`prototype/systems/session-save-store.mjs` implements version 1 local browser persistence. The payload includes the progression state, player X/Z/floor/health/resource and Warden health. Save data is restored only when progression references validate and the saved player coordinates resolve to the same physical region named by the progression state. This prevents a modified local save from placing the player inside a conceptual or mismatched region.

The playtest exposes Save and Load controls. Automated browser coverage verifies persistence across a full page reload and rejection of a tampered conceptual-region save. This closes the browser reference persistence task only. Unreal SaveGame, platform storage, encryption, cloud sync, backups, migrations and human-tested checkpoint UX remain unimplemented. Checkpoint assignment remains prohibited for regions without `validated_runtime` geometry.
