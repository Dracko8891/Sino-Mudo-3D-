# Production Roadmap — Sino Mudo 3D

**Review baseline:** production cycle branch from `main`; browser evidence from Actions run [51085909938](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51085909938) on `research/combat-vertical-slice`.  
**Truth rule:** checked items mean completed with repository evidence. Experimental browser validation is not Unreal acceptance.

## Phase 0 — Foundation
- [x] Establish project codename and repository.
- [x] Record product pillars and IP boundaries.
- [x] Define initial castle architecture principles.
- [x] Define provisional technical direction (Unreal Engine 5 family only).
- [ ] Confirm target platform and minimum hardware.
- [ ] Confirm exact engine version and project template.
- [ ] Approve technical architecture decision record.

**Current state:** partially complete. A technical baseline proposal exists in `docs/TECHNICAL_BASELINE_PROPOSAL.md`; it is not approved.  
**Exit gate:** CEO approves scope, platform, minimum hardware, exact engine version and technical assumptions.

## Phase 1 — Castle blockout
- [x] Create an experimental two-floor browser blockout.
- [x] Represent a provisional vertical connection and initial room graph.
- [x] Add experimental exploration route and progression graph on research branches.
- [x] Define engine-independent world-data schema and physical-geometry diagnostic (current data remains provisional; diagnostic reports blockers).\n- [ ] Approve physical room-volume classification and floor/ceiling geometry.
- [ ] Dimension all portals, openings, stair landings and head clearances.
- [ ] Freeze authoritative room/connection data after architecture sign-off.
- [ ] Validate collision, navigation and camera in the approved final engine.
- [ ] Record a human traversal playtest on a reproducible target build.

**Current state:** browser prototype and automated browser checks exist. A versioned schema and diagnostic now exist; the current graph reports four vertical overlaps, nine undimensioned portals and three missing stair clearance/landing values. Physical architecture is not signed off. See `docs/INITIAL_WING_ARCHITECTURE_AUDIT.md` and `docs/WORLD_DATA_CONTRACT.md`.  
**Exit gate:** tester navigates the wing in a reproducible target-engine build without broken connections, collision defects or ambiguous spatial layout.

## Phase 2 — Player foundation
- [ ] Third-person movement and camera in the approved engine.
- [ ] Stairs, slopes and doorway traversal.
- [ ] Interaction framework.
- [ ] Lock-on prototype, if approved.
- [ ] Save and reload at a valid checkpoint.

**Exit gate:** stable traversal in the approved engine blockout.

## Phase 3 — Combat vertical slice
- [x] Experimental browser encounter simulation and automated assertions.
- [ ] Basic attack chain in the approved engine.
- [ ] One defensive action in the approved engine.
- [ ] One special ability in the approved engine.
- [ ] One enemy with readable telegraphs in the approved engine.
- [ ] Damage, hit reaction and stagger rules.
- [ ] Independent combat QA and tuning report.

**Current state:** browser combat experiment only; not production gameplay.  
**Exit gate:** combat is responsive, readable and repeatable in a reproducible target-engine build.

## Phase 4 — RPG loop
- [ ] Inventory and equipment.
- [ ] One key item or ability unlock.
- [ ] One route that changes after the unlock.
- [ ] Progression persistence.
- [ ] UI and usability tests.

**Exit gate:** player experiences a complete explore → acquire → unlock loop in the target build.

## Phase 5 — Vertical slice review
- [ ] Art direction pass.
- [ ] Lighting and audio pass.
- [ ] Performance profiling on approved minimum hardware.
- [ ] Accessibility review.
- [ ] Regression test.
- [ ] Owner acceptance review.

**Exit gate:** written acceptance based on a reproducible packaged build and independent QA evidence.

## Current critical path
1. DES-01 + ART-01: resolve the physical wing options and submit measured sections for CEO decision.
2. ENG-02 + ENG-03: deliver the data contract and reproducible engine foundation proposal.
3. PROD-03: keep roadmap, execution board, risk register and PR evidence synchronized.
4. QA-01 + QA-03: prepare independent architecture, functional, performance and compatibility gates.
5. PRJ-04: review and recommend the technical architecture; CEO approves platform, hardware and engine baseline.

## Scope control
Do not expand to the entire castle, full narrative, large enemy roster or cinematic production until the vertical slice passes. Any scope expansion requires an impact assessment.


## Gameplay foundation update — 2026-12-24

- [x] Import isolated browser gameplay sandbox and its existing deterministic Playwright test.
- [x] Integrate exploration route and progression graph from the research branch.
- [x] Add JSON Schema and semantic validation for progression and route data.
- [x] Document runtime module boundaries and progression/save invariants.
- [ ] Execute the imported Playwright suite on this production branch and resolve regressions.
- [ ] Replace the sandbox's independent hardcoded geometry with a data-driven preview after physical architecture sign-off.
- [ ] Implement the approved runtime systems in the selected engine.

**Status:** data and sandbox foundation integrated on `production/gameplay-systems-foundation`; gameplay CI verification pending. The browser simulation is not an Unreal build or production acceptance.


## Gameplay systems foundation status — 2026-12-24

- [x] Isolated browser gameplay sandbox integrated on `production/gameplay-systems-foundation`.
- [x] Exploration route and progression graph integrated with dedicated JSON Schemas and semantic validators.
- [x] Route visualization consumes authored route data and stair tread waypoints.
- [x] Deterministic progression reference engine implemented and unit-tested.
- [x] Versioned save-state schema, fixture and semantic validator added.
- [x] Browser sandbox and automated Playwright suite passed Actions run #85.
- [ ] Connect browser simulation to the authoritative world/progression data without bypassing unresolved geometry.
- [ ] Implement production modules and persistent save/load in the approved Unreal baseline.
- [ ] Pass physical architecture, final-engine traversal and packaged-build QA.

**Important:** the browser simulation and reference logic are verified experimental artifacts, not a production game build. Physical architecture blockers and engine decisions remain open.
