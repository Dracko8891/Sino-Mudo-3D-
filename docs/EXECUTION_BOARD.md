# Execution Board — Initial Activation

**Date opened:** 2026-12-21  
**Owner:** Majority CEO  
**Timezone:** America/Fortaleza  
**Status:** Foundation established; production is in specification and validation. Vertical slice is not yet playable.

## Workstream tickets

| Priority | Workstream | Functional owners | GitHub task |
|---|---|---|---|
| P0 | Physical castle blockout validation | DES-01, ART-01 | [Issue #1](https://github.com/Dracko8891/Sino-Mudo-3D-/issues/1) |
| P0 | Castle data model and Unreal foundation | ENG-02, ENG-03 | [Issue #2](https://github.com/Dracko8891/Sino-Mudo-3D-/issues/2) |
| P0 | Player and combat vertical slice specification | ENG-01, DES-02, ART-02 | [Issue #3](https://github.com/Dracko8891/Sino-Mudo-3D-/issues/3) |
| P0 | Vertical-slice QA plan | QA-01, QA-02, QA-03 | [Issue #6](https://github.com/Dracko8891/Sino-Mudo-3D-/issues/6) |
| P0 | Executive integration and scope gate | PRJ-01 to PRJ-06 | [Issue #9](https://github.com/Dracko8891/Sino-Mudo-3D-/issues/9) |
| P1 | Original world bible | DES-03 | [Issue #4](https://github.com/Dracko8891/Sino-Mudo-3D-/issues/4) |
| P1 | Visual direction and UI | ART-02, ART-03 | [Issue #5](https://github.com/Dracko8891/Sino-Mudo-3D-/issues/5) |
| P1 | Production board, risk and release pipeline | PROD-01, PROD-02, PROD-03 | [Issue #7](https://github.com/Dracko8891/Sino-Mudo-3D-/issues/7) |
| P2 | Audio, localization and product support | AUD-01, OPS-01 | [Issue #8](https://github.com/Dracko8891/Sino-Mudo-3D-/issues/8) |

## Verified repository artifacts

- `prototype/index.html`: interactive Three.js architectural blockout.
- `prototype/playtest.html`: experimental playable 3D blockout with keyboard movement, staircase traversal, interaction and live collision/progression diagnostics.
- `tests/playtest-browser.mjs`: Chromium browser test for movement, boundary blocking, chapel interaction and gate feedback.
- `prototype/README.md`: launch instructions, controls and limitations.
- `.github/workflows/deploy-prototype.yml`: GitHub Pages deployment workflow with JavaScript syntax validation.
- `docs/AGENT_ORGANIZATION.md`: role roster, specialization, governance and reporting model.
- `docs/GAME_DESIGN_DOCUMENT.md`: initial game design.
- `docs/CASTLE_ARCHITECTURE.md`: spatial architecture specification.
- `docs/VERTICAL_SLICE_SPEC.md`: original player, traversal and combat slice specification (design baseline; not implemented).
- `docs/VERTICAL_SLICE_QA.md`: reproducible QA matrix and evidence policy (test design; gameplay tests not run).
- `docs/EXPLORATION_REFERENCE_TO_3D.md`: structural analysis of interconnected exploration and original 3D adaptation rules.
- `world/initial-wing-exploration.json`: 11 spatial route nodes, 14 exploration steps, portal waypoints and 29 explicit staircase tread waypoints.
- `tests/validate-exploration-route.mjs`: validates route references, room bounds, walk elevations, portal coordinates and stair tread geometry.
- `world/exploration-progression.json`: original ability-gated progression graph, world-state transition, return shortcuts and conceptual future regions.
- `tests/validate-exploration-progression.mjs`: validates ability/gate references, progression chain and separation of conceptual regions from built rooms.

## Prototype scope delivered

- Two floor elevations.
- Ground-floor entrance, central hall, chapel, west wing and east wing.
- Upper galleries arranged around an open central atrium.
- A 29-riser staircase represented with incremental geometry; total rise is provisional at 5.0 m.
- Two tower volumes with floor plates.
- Orbit, zoom, plan/side/perspective views and floor isolation.
- Clickable room inspection panels.

## Verification status

| Check | Status | Evidence |
|---|---|---|
| Files committed to main | Confirmed | GitHub commits in repository history |
| 9 initial workstream issues opened | Confirmed | Issues #1–#9 |
| Pages publishing blocker tracked | Confirmed | Issue #10 |
| Stair riser geometry corrected | Confirmed in source | `prototype/index.html` |
| Floor-isolation click filtering added | Confirmed in source | `prototype/index.html` |
| Architectural viewer browser runtime | Not yet verified | No browser execution evidence |
| Interactive 3D playtest browser test | Core checks passed; expanded stair/void checks pending | [GitHub Actions #22](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/50924062178) passed the initial Chromium suite; stair ascent/descent and unsupported stairwell-floor assertions were added afterward and await a new run |
| GitHub Pages deployment | Not yet verified | Workflow created; deployment result not yet confirmed |
| Unreal Engine project/build | Not created | Engine setup is tracked in Issue #2 |
| Playable character/combat | Not created | Specifications tracked in Issue #3 |
| 3D route overlay and clickable stage markers | Implemented in viewer source; browser runtime not yet verified | `prototype/index.html` |
| Stair route geometry | 29 waypoints checked against riser count, tread depth and floor rise in-session | `world/initial-wing-exploration.json`, `tests/validate-exploration-route.mjs` |
| Route data consistency | JSON, room bounds, walk elevations and cross-references passed; GitHub Actions run #17 passed | `world/initial-wing-exploration.json`, `tests/validate-exploration-route.mjs` |
| Ability-gated progression model | 9 regions, 10 connections, 6 gates, 3 ability unlocks, 11 progression beats and an explicit alternate-state transition; all 9 regions reachable in simulation and CI run #17 passed | `world/exploration-progression.json`, `tests/validate-exploration-progression.mjs` |

## Reporting protocol

A role ID in an issue identifies the accountable function, not a separate GitHub account or a persistent autonomous process. Do not report an agent as having executed work unless a commit, test result, artifact or other verifiable output exists.

The CEO remains the final approver. P0 items are the critical path for the first vertical slice.

## Additional architecture implementation

- `world/initial-wing.json`: authoritative initial room and connection graph.
- `tests/validate-castle.mjs`: checks unique room/connection IDs, valid level references, stair vertical-rise consistency and reachability from the entrance.
- Upper east gallery in the visual prototype is cut into four floor platforms around the stairwell void.
- Stair flight updated to 29 incremental risers for the provisional 5.0 m elevation change.

## Production artifacts added

- `docs/VERTICAL_SLICE_SPEC.md`: defines the first playable scope, player states, a small original combat kit, one basic enemy, encounter acceptance and open technical decisions. It is a specification, not a playable implementation.
- `docs/VERTICAL_SLICE_QA.md`: defines severity, reproducible test cases and evidence requirements. Gameplay tests remain not run until a build exists.
- `docs/EXPLORATION_REFERENCE_TO_3D.md`: records the exploration analysis, original 3D progression model, proposed regions, alternate world state and toolchain.
- `world/initial-wing-exploration.json`: route data for the existing nine-room blockout, including portal coordinates, a 14-step navigation sequence and 29 staircase tread waypoints.
- `prototype/index.html`: adds a route overlay, stage navigation, active-step highlighting, clickable route markers and a stair polyline following the individual tread elevations. This remains an architectural viewer, not a playable character controller.
- `tests/validate-exploration-route.mjs`: checks route nodes, room bounds, walk elevations, room/connection references, portal coordinates and staircase waypoint geometry.
- `world/exploration-progression.json`: defines an original ability-gated route, three unlockable traversal abilities, return shortcuts and an explicit Ressonância Velada state transition. The progression simulation reaches all nine regions; four future regions remain conceptual and have no invented coordinates.
- `tests/validate-exploration-progression.mjs`: validates graph references and the ability/gate sequence. The model is design data, not implemented gameplay.
- `prototype/README.md`: documents the new route controls and their limitations.
- `.github/workflows/validate.yml`: includes route validation and enables push validation on `research/**` branches. A successful CI run for this branch has not yet been observed.

## CI incident

The first CI attempt failed in the shell/AWK extraction command before JavaScript or graph validation ran. The AWK matcher was rewritten using `index($0, "</script>")`. The corrected workflow was subsequently executed in run [#8](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/50845203263). JavaScript syntax validation and castle graph validation passed.

## Publishing gate

- [Issue #10 — Enable GitHub Pages](https://github.com/Dracko8891/Sino-Mudo-3D-/issues/10).
- Workflow run [#8](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/50845203263) confirmed JavaScript syntax validation and castle graph validation passed. The job then failed at `configure-pages` because this repository has not enabled/configured GitHub Pages.
- Publishing is now separated into a manual workflow. The independent validation workflow checks prototype syntax and castle graph changes on matching pushes.
- Public preview URL is not yet confirmed; do not treat the prototype as published until a successful Pages deployment supplies a working URL.

## Interactive playtest implementation

- `prototype/playtest.html` adds a separate 3D movement sandbox for the existing initial-wing blockout. It is an experimental playtest, not the final game or Unreal build.
- Keyboard movement (WASD/arrows), interaction (E), reset (R), stair elevation, walkable-area bounds, chapel ability pickup and logical archive-gate feedback are implemented.
- The diagnostics panel reports coordinates, floor/elevation, blocked movement count, last boundary collision, ability state and world state.
- A discontinuity at the upper stair landing was identified during implementation and corrected by adding an overlapping landing platform and extending the walkable transition.
- `tests/playtest-browser.mjs` uses Playwright/Chromium to check browser startup, keyboard movement, collision blocking, chapel interaction and gate-state updates.
- The validation workflow installs Chromium and runs the browser test. GitHub Actions run [#22](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/50924062178) completed successfully for the initial interactive browser checks. Expanded assertions for stair ascent/descent and the upper stairwell void were committed afterward; no CI result for those additions is currently available.
- The archive and later regions remain conceptual. The gate status is a progression simulation, not a claim that those rooms are physically built.


## Combat sandbox — implementation in progress

- Branch: `research/combat-vertical-slice`.
- `prototype/playtest.html`: adds a primitive Guardião enemy, player/enemy health, a three-step light chain, heavy attack, dodge window, resource-gated Pulso de Ressonância, telegraph/recovery states and HUD diagnostics.
- `tests/playtest-browser.mjs`: adds automated checks for unavoided enemy damage, timed dodge, range rejection, attack chain, heavy damage, special resource consumption and enemy defeat.
- `prototype/README.md`: documents controls and explicitly labels the browser combat as experimental.
- Exact tuning values are provisional test values, not balance decisions.
- Status: implementation committed; CI result pending. This is not an Unreal build or vertical-slice acceptance.
