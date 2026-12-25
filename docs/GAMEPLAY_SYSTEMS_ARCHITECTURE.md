# Gameplay Systems Architecture

**Status:** experimental design and browser sandbox integration. Not a production gameplay implementation.
**Accountability:** PRJ-05, ENG-01, ENG-02, DES-01, DES-02, QA-01, QA-02, PROD-03.

## 1. Architectural separation

The project has three distinct layers:

1. **Authoritative design data:** `world/initial-wing.json`, `world/initial-wing-exploration.json`, and `world/exploration-progression.json`.
2. **Diagnostic and simulation clients:** `prototype/architecture-diagnostic.html` visualizes architecture; `prototype/playtest.html` simulates traversal, a single ability gate, a test enemy and combat inputs.
3. **Future production runtime:** Unreal modules consume the approved data contract. They do not inherit browser prototype assumptions or hand-maintained duplicate topology.

The browser playtest is a deliberately isolated sandbox. Its simplified geometry is not authoritative architectural geometry and its combat timings/damage are tuning placeholders. It must not be used to claim Unreal readiness, production balance, final collision or a finished playable build.

## 2. Runtime module boundaries

| Module | Owns | Does not own |
|---|---|---|
| WorldData | schema versions, IDs, data loading and migration | player state or rendering |
| WorldGraph | room/region registry and physical adjacency | discovery or unlock policy |
| Traversal | movement surfaces, connectors and traversal checks | narrative quest state |
| AccessRules | gate requirements and evaluation | physical portal dimensions |
| Discovery | visited rooms, landmarks and revealed clues | whether geometry physically exists |
| Progression | abilities, milestones, world events and state transitions | collision or navigation |
| Combat | player action state, hit events, enemy state and resources | world topology |
| Interaction | prompts, usable objects and interaction validation | save-file serialization |
| SaveGame | versioned persistent state and migrations | static world design |
| MapUI | discovered topology, floor selection and elevation | authoring source data |
| Diagnostics | logs, traces, test hooks and build metadata | silently changing game state |

A physical connection and its access rule are separate records. A connection may be physically present but locked; an undiscovered connection may be physically open; a conceptual region is never traversable until geometry is approved and implemented.

## 3. Progression state model

Persistent player/world state must distinguish:
- `visitedRegionIds`: discovery state, never grants access by itself.
- `abilityIds`: permanent acquired capabilities.
- `worldStateId`: exactly one active world configuration.
- `worldEventIds`: one-shot events such as activating a counterweight.
- `unlockedShortcutIds`: persistent shortcut flags.
- `completedBeatIds`: progression objective completion.
- `checkpointId`: a stable, validated save location.

Gate evaluation is pure and deterministic:
1. Resolve the gate by stable ID.
2. Verify every required ability.
3. Verify every required world state.
4. Verify any declared world event.
5. Return `open` or a structured list of missing requirements.
6. Never mutate save state as a side effect of evaluating a gate.

A progression event is applied transactionally: validate preconditions, append the event/ability/state change, validate the resulting state, then persist. Duplicate event delivery must be idempotent. Save migrations must preserve stable IDs and must not silently grant missing abilities.

## 4. Exploration and map model

The architectural graph defines physical connections. The progression graph references those connections but may also include conceptual future regions. The route graph provides authored navigation waypoints for tutorial/playtest routes.

The player map is derived from discovery state:
- unexplored region: hidden;
- discovered region: shown on its floor;
- known physical connection: shown only when its existence is confirmed;
- locked gate: shown as blocked only after the player has discovered it;
- conceptual region: never shown as a built room;
- vertical connector: represented with explicit floor/elevation transition.

Map rendering must not infer adjacency from nearby coordinates. Only validated graph edges can create a route.

## 5. Combat subsystem boundary

The combat runtime should use an explicit action state machine:
- idle / locomotion;
- startup;
- active;
- recovery;
- hit reaction / stagger;
- dodge;
- interrupted;
- defeated.

Each attack instance receives a unique ID. Hit registration is a separate event, limited to its active window and deduplicated per target/attack ID. Resource validation occurs before action start. Enemy telegraphs and attack phases are timestamped for QA. Damage, stagger and interruption remain separate outcomes.

The browser sandbox currently simplifies this: attacks apply deterministic test damage immediately and the test enemy has one telegraphed action. This is suitable for loop smoke tests only, not combat feel or final balance acceptance.

## 6. First vertical slice loop

1. Enter the vestibule and orient at the central hall.
2. Explore the north chapel and discover the original `resonance_sense` ability.
3. Return to the hall and inspect the ability-gated archive seal.
4. Later, acquire `mechanism_attunement` in the conceptual archive.
5. Open a return shortcut and use the workshop route.
6. Acquire `veil_step`, then activate the `resonance_veiled` world state.
7. Access the conceptual crypt only after both ability and world-state requirements are met.

Only the initial wing and chapel interaction exist in the browser sandbox. Archive, workshop, tower, crypt and their geometry remain conceptual. This is a progression design chain, not a completed campaign.

## 7. Persistence and softlock prevention

Required future invariants:
- Every mandatory progression beat is reachable from the entry state.
- Every mandatory gate has at least one valid acquisition path.
- No mandatory ability is placed behind a gate that requires itself.
- A one-way transition must have an intentional return or explicit warning.
- A world-state change must not strand the player outside all valid exits.
- Save points may only commit when the player is in a validated safe region.
- Loading an old save runs a versioned migration and then validates region, checkpoint, abilities and active world state.
- If a save references removed content, migration moves the player to a declared safe fallback without deleting acquired progress.

## 8. QA ownership and evidence

| Role | Independent check |
|---|---|
| DES-01 | route readability, loops, gates, return paths and landmark use |
| ENG-02 | deterministic gate evaluation, world events and region connectivity |
| ENG-01 | controller/camera/interaction behavior |
| DES-02 + QA-02 | combat action rules, telegraphs, hit registration and resource boundaries |
| QA-01 | progression reachability, persistence and softlock matrix |
| QA-03 | performance, compatibility and packaged-build stability |
| PROD-03 | traceability from design requirement to test and exact commit |

No acceptance is inherited from a document. Runtime evidence must identify the build, commit, test case and reproducible result.

## 9. Current limitations

- Physical wing geometry remains blocked by the architecture diagnostic.
- The browser playtest uses a separate simplified geometry model.
- Only one ability interaction and one gate feedback path are exercised in the browser.
- No production SaveGame, map UI, inventory or full progression runtime exists.
- No Unreal project, packaged build or final-engine test is claimed.


## 10. Executable reference progression engine

`prototype/systems/progression-engine.mjs` implements a pure, deterministic reference layer for gate evaluation, region entry, progression-beat completion, state validation and checkpoint eligibility.

It deliberately refuses traversal into `conceptual_only` regions even when logical gate requirements are met. Gate evaluation does not mutate state. Beat completion is idempotent. Checkpoints are rejected unless the region is marked `validated_runtime`.

The module is a testable reference implementation, not an Unreal module and not yet connected to the browser sandbox or a persistent save system. Its invariants are exercised by `tests/progression-engine.test.mjs`.


## 11. Versioned save-state boundary

- Schema: `schemas/save-state.schema.json`.
- Synthetic fixture: `world/save-state-fixture.json`.
- Semantic cross-reference check: `tests/validate-save-state.cjs`.
- Runtime reference restore validation: `restoreState` in `prototype/systems/progression-engine.mjs`.

Restore rejects unsupported schema versions and states that point to unknown IDs, conceptual current regions, invalid world events/shortcuts or checkpoints outside runtime-validated geometry. This is not yet disk persistence, platform storage, encryption, backup-slot handling or a released-save migration system.


Save restoration additionally verifies that the current region is marked as visited and that no visited region remains `conceptual_only`. This prevents inconsistent or premature saves from creating impossible player locations.


## 12. Browser sandbox data integration

The gameplay sandbox now loads `world/initial-wing.json` and `world/exploration-progression.json`, then creates the same pure progression reference engine exercised by Node tests. Movement across mapped portal boundaries updates the current region through the graph; stair transitions are recorded only when the player exits the stair volume at a landing. The chapel interaction completes beat `P02`, and the archive seal reads the graph's gate requirements.

The Playwright test server serves the exact source JSON and engine module. Test-only teleport uses a graph path and cannot assign a conceptual region or bypass a locked edge. The sandbox geometry itself remains simplified and provisional.


The data-driven browser integration and its full Playwright workflow passed Actions run [#99](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51626201808). This is evidence for the isolated browser simulation only; it does not validate final collision, physical architecture or Unreal runtime behavior.


## 13. Combat action state machine — production increment

The browser playtest now uses `prototype/systems/combat-action-machine.mjs` for light and heavy attacks. Actions advance through startup, active hit window and recovery; damage is registered only when the active window opens. Each action receives a unique attack ID, and the input buffer accepts at most one follow-up inside a bounded window. Dodge and special actions cannot overlap an active light/heavy action. The initial timings are test tuning values, not final combat balance.

The Node unit suite checks phase timing, one-shot hit-window emission, unique IDs, bounded buffering, completion and reset. Playwright additionally verifies that the visible attack loop waits for the hit window and returns to idle after recovery. This remains a browser reference implementation, not an Unreal combat module or final animation/feel acceptance.


## 14. Warden combat AI state machine

The browser reference now separates the Warden's decision timing from rendering and player input through `prototype/systems/warden-combat-ai.mjs`. Its deterministic phases are `idle`, `telegraph`, `attack` and `recover`. Autonomous engagement requires the player to be inside the configured 4.8-unit engage range and the cooldown to have elapsed. A manual trigger exists only to make automated scenarios reproducible.

The machine emits explicit telegraph, strike, recovery and completion events. A valid player hit during telegraph or the active attack phase interrupts the pending strike and forces recovery; a hit after the strike cannot retroactively cancel damage. The browser playtest maps those events to the Guardião's visible state and the existing warning ring.

The current timing, range and damage values are prototype tuning, not final combat balance. The AI is deterministic reference logic and has not yet been ported to Unreal behavior trees, StateTree or animation notifies.


## 15. Player defeat and reset contract

The browser playtest treats zero player health as a terminal session state. Movement, interaction, light/heavy attacks, dodge, special ability and manual enemy triggers are rejected while defeated. The Warden AI is reset and stops attacking once the player reaches zero health. The visible diagnostic explicitly reports the defeated state. The session reset restores player health, enemy state, progression state, combat action state and Warden AI timing.

This is a reference-session contract. A production build still needs a designed death/retry screen, checkpoint policy, save integration and final UX/animation.


## 16. Browser session persistence

The experimental browser playtest now uses `prototype/systems/session-save-store.mjs` as a versioned local Storage adapter. It persists the progression engine state, player position/floor/health/resource and Warden health. The store validates the progression state through `restoreState`, rejects invalid numeric ranges, distinguishes missing/corrupt/unsupported data and reports storage API failures without throwing.

Before applying a loaded snapshot, the playtest resolves the saved coordinates against the authored room graph and requires the physical room ID to match the saved progression region. The Playwright suite verifies ability/region/position restoration across a full reload and rejects a tampered save targeting the conceptual archive.

This is browser-local persistence only. It does not establish Unreal SaveGame compatibility, encryption, cloud synchronization, backup slots, migration policy or production checkpoint acceptance.


## 17. Dynamic initial-wing objective guidance

The browser HUD now derives the active objective from progression state and the Archive gate. Before the chapel beat, the player is directed to acquire Resonance Sense. After acquisition, the objective directs the player back to the Great Hall to inspect the Archive seal. Once the seal recognizes the ability, the objective reports the logical completion while explicitly stating that the Archive still lacks validated physical geometry.

The objective is UI guidance over the existing progression graph. It does not create a physical room, bypass a gate or mark conceptual geometry as built.
