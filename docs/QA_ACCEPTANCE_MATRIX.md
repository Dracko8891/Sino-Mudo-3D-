# Independent QA Acceptance Matrix — Initial Production Cycle

**Status:** test design and evidence contract; execution is blocked until a target build exists  
**Owners:** QA-01 (functional/progression), QA-03 (performance/compatibility)  
**Independent reporting:** LEAD-QA; critical defects may escalate directly to CEO  
**Technical dependency:** PRJ-04 approval and ENG-03 reproducible build

## 1. Rules

- QA verifies evidence independently; implementation owners do not self-accept their work.
- A test is PASS only when run against the identified build/commit and its evidence is attached.
- No build or unavailable target means BLOCKED or NOT RUN, never PASS.
- Browser prototype results are recorded separately from Unreal results.
- Every defect includes build/commit, environment, exact steps, expected/actual result, severity and evidence.

## 2. Architecture and data tests

| ID | Test | Expected result | Required evidence |
|---|---|---|---|
| ARC-001 | Validate room IDs and schema | IDs unique; schema version supported | Validator output |
| ARC-002 | Validate room volumes against floor plates | No unintended volume/slab intersections | Geometry report + section views |
| ARC-003 | Validate portal dimensions | Every connection has a valid opening and endpoints | Portal report |
| ARC-004 | Validate vertical connectors | Stair/connector endpoints meet floor datums; clearance valid | Dimensioned section + geometry check |
| ARC-005 | Validate graph reachability | Required rooms reachable through declared connections | Graph validator output |
| ARC-006 | Validate one-way/gated routes | Access rules match progression design; no unintended softlock | State/path test report |

## 3. Functional traversal tests (Unreal build required)

| ID | Test | Expected result | Required evidence |
|---|---|---|---|
| TRV-001 | Walk/run in four directions and diagonals | Consistent camera-relative movement | Capture + input/state log |
| TRV-002 | Wall and obstacle collision | No pass-through or unintended snag | Reproduction + capture |
| TRV-003 | Ascend and descend main stair | Continuous traversal; no fall-through or capsule snag | Video + collision/state log |
| TRV-004 | Stair landing and head clearance | No camera/capsule collision at transitions | Video + dimensions |
| TRV-005 | Door and portal traversal | Player passes only through valid openings | Capture + portal dimensions |
| CAM-001 | Camera near walls/corners | No severe clipping or loss of control | Capture |
| PRO-001 | Traverse all required rooms | No broken or false connections | Route recording + graph path |

## 4. Performance and compatibility tests (target hardware required)

| ID | Test | Expected result | Required evidence |
|---|---|---|---|
| PERF-001 | Capture frame-time baseline in fixed route | Meets CEO-approved target on named hardware | CSV/profile capture |
| PERF-002 | Memory and streaming observation | No unbounded growth or blocking hitch beyond approved budget | Profiler capture |
| COMP-001 | Clean build on declared OS/toolchain | Reproducible build | Build log |
| COMP-002 | Input devices in approved scope | Inputs map consistently | Test record |
| CRASH-001 | Repeat route/encounter soak | No crash or unrecoverable state | Session log |

No numeric FPS, memory or hardware threshold is invented here. PRJ-04 proposes measurable budgets after the CEO approves the target platform and hardware.

## 5. Defect severity

- **Blocker:** prevents launch, progression or completion of the slice.
- **Critical:** core traversal, camera, collision or build is unusable.
- **High:** major feature fails with limited workaround.
- **Medium:** localized defect with limited impact.
- **Low:** cosmetic or minor usability issue.

## 6. Current status

| Area | Status | Reason |
|---|---|---|
| Browser syntax/graph/progression checks | Previously passed on experimental branch | Evidence belongs to browser prototype only |
| Physical architecture sign-off | BLOCKED | Room-volume overlap and incomplete portal/stair dimensions |
| Unreal functional traversal | NOT RUN | No Unreal project/build |
| Unreal performance/compatibility | BLOCKED | Target hardware and build not approved |
| Vertical-slice acceptance | NOT ACCEPTED | No reproducible final-engine build |

## 7. Exit gate

QA-01 and QA-03 may recommend acceptance only after:
1. Architecture audit is signed off.
2. Engine/platform baseline is approved.
3. Clean packaged build is reproducible.
4. Applicable functional, progression, performance and compatibility tests pass.
5. No open Blocker or Critical defects remain.
6. Evidence is linked to the exact release candidate commit/build.


## 8. Browser simulation and pure progression-engine tests

These tests validate design logic and the isolated browser sandbox only. They do not satisfy Unreal runtime acceptance.

| ID | Test | Expected result | Evidence |
|---|---|---|---|
| SIM-001 | Route node and connection consistency | Each route step maps to matching physical endpoints; stair path uses explicit tread waypoints | `validate-exploration-route.mjs` |
| SIM-002 | Progression gate evaluation | Missing ability, world-state and event requirements are reported deterministically | `progression-engine.test.mjs` |
| SIM-003 | Progression beat application | Beat grants are idempotent and reject wrong-region or unmet requirements | Node test output |
| SIM-004 | Conceptual region safety | Gate access cannot make a conceptual region physically traversable | Node test output |
| SIM-005 | Checkpoint safety | Checkpoints reject provisional/conceptual geometry and accept only runtime-validated regions | Node test output |
| SIM-006 | Browser playtest | Traversal, stair ascent/descent, ability interaction, combat, resource boundary, touch layout and automated accessibility smoke checks | Playwright output |

Current execution state: route/progression schema and semantic checks have passed in prior run #74; pure progression-engine tests passed in run #76. Browser Playwright was not reached in those runs because the runner attempted to install browser dependencies on an unsupported `ubuntu-latest` image. The workflow is now pinned to Ubuntu 24.04; a fresh run must confirm the complete suite.


### Save-state verification cases

| ID | Test | Expected result | Evidence |
|---|---|---|---|
| SIM-007 | Save-state schema and graph references | Every region, ability, world state, event, shortcut and beat reference resolves | `validate-save-state.cjs` |
| SIM-008 | Restore validation | Reject unsupported versions and conceptual current regions; accept valid v1 state | `progression-engine.test.mjs` |


## 9. Verified browser sandbox result — Actions #85

**Status: PASS · browser sandbox only**

Actions run [#85](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51624824414) passed the complete CI sequence, including:
- world, route, progression and save-state schema validation;
- physical reference and endpoint checks for the route, including all 29 stair tread waypoints;
- progression reachability and deterministic reference-engine tests;
- save-state cross-reference checks;
- Playwright browser playtest covering movement, collision, stair ascent/descent, ability gate, enemy telegraph, dodge, attack chain, resource boundary, special action, enemy defeat, mobile controls and automated accessibility smoke checks.

This result is limited to the isolated Three.js sandbox and pure Node reference logic. Physical architecture remains BLOCKED with 16 findings. Unreal traversal, Unreal combat, packaged build, target-hardware performance and final-engine compatibility remain NOT RUN.


### Data-driven sandbox progression cases

The browser suite now also verifies that:
- movement through the entry/hall/chapter route updates `currentRegionId` and `visitedRegionIds`;
- the upper stair landing changes the logical region to `gallery_east`;
- descending past the lower landing returns the state to `arsenal_east`;
- the chapel ability beat is completed only while the progression engine is in `chapel_north`;
- test teleport follows valid graph edges instead of assigning a room ID directly.


## 10. Data-driven browser progression verification — Actions #99

**Status: PASS · experimental browser sandbox**

Actions run [#99](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51626201808) passed the full workflow with the browser sandbox consuming the source world/progression graphs and reference progression engine. The Playwright suite now verifies logical region transitions on the upper and lower stair landings, graph-based test teleport, chapel beat completion, ability gate state and touch pointer input. The automated accessibility smoke check also passed after the diagnostics panel was made keyboard-focusable.

The exact latest head is being checked again with an additional assertion that confirms the touch key remains active during the pointer hold. This is a regression-strengthening run, not a change to the acceptance scope.


**Latest evidence:** Actions run [#102](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51626500507) passed the complete workflow on the latest documented head, including the graph-driven browser progression and touch pointer assertion. The result is limited to the experimental browser sandbox and reference logic.
