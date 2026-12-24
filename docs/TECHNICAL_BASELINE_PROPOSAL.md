# Technical Baseline Proposal — Sino Mudo 3D

**Status:** proposal for decision; not an approved engine baseline  
**Accountable roles:** ENG-02 (world systems/data), ENG-03 (engine/tools/build), PRJ-04 (technical approval)  
**Executive escalation:** Group CEO / CEO

## 1. Current verified state

- Repository contains a browser-based Three.js architectural viewer and experimental playtest.
- The repository README describes Unreal Engine 5 as a provisional target.
- No Unreal project descriptor, source project, packaged build or Unreal automation result is evidenced in the reviewed default branch.
- Existing browser CI validates JavaScript, graph/progression data and a browser playtest. It is not an Unreal build pipeline.

## 2. Proposed first production target

**Proposal for CEO decision:** Windows PC as the first development and validation target, with Unreal Engine 5 as the engine family. This is a planning proposal only. Minimum hardware, exact engine minor version, rendering path and project template remain unapproved.

Rationale:
- The existing project documentation already identifies Unreal Engine 5 as provisional.
- A single initial platform reduces build, input, performance and QA combinations during the first slice.
- The first slice is a two-floor indoor blockout; production should prioritize collision, traversal, camera and repeatable packaging over high-end rendering.

No exact engine version or hardware requirement is selected in this document. ENG-03 must compare currently supported UE5 releases, plugin compatibility, source-control workflow and target hardware before PRJ-04 recommends a pinned version.

## 3. Required architecture package

### ENG-02 — world data contract
Define versioned, engine-independent source data for:
- Room/area identity, region and floor datum.
- World-space bounds and vertical volume.
- Portal geometry: plane, width, height, sill and endpoints.
- Traversal connectors: stairs, ramps, lifts, ladders, bridges and shafts.
- Access conditions and progression state.
- Navigation/collision validation state.
- Streaming/visibility metadata.
- Stable IDs and migration policy.

Provide JSON Schema (or equivalent typed schema), example data derived only from approved measurements, validation rules and import/export contract. The current `world/initial-wing.json` remains provisional until the physical audit is accepted.

### ENG-03 — engine foundation
Prepare a reproducible technical spike, not a claimed finished game:
- Pinned engine version and project template recommendation.
- Repository layout and ignore/LFS policy.
- Input, character, collision and world-data module boundaries.
- Automated build/validation command and CI runner requirements.
- Development build packaging procedure.
- Performance capture baseline and target hardware assumptions.
- Third-party plugin/license inventory.

Do not introduce paid or third-party plugins without a license and compatibility review.

### PRJ-04 — architecture review
Review the proposed data contract, module boundaries, build reproducibility, engine/version compatibility, source-control policy and performance risks. Return a signed ADR with accepted/rejected alternatives and unresolved decisions.

## 4. Technical decision gates

| Decision | Current status | Required approver |
|---|---|---|
| First target platform | Proposed Windows PC; not approved | CEO |
| Engine family | Unreal Engine 5 provisional | CEO / PRJ-04 recommendation |
| Exact engine version | Open | CEO after PRJ-04 |
| Minimum hardware | Open | CEO |
| Player movement model | Open: root motion vs code-driven | PRJ-04 + ENG-01 |
| World source of truth | Proposed versioned engine-independent data | PRJ-04 |
| Build/CI environment | Open | ENG-03 + PRJ-04 |

## 5. Evidence required for acceptance

- Architecture Decision Record with dated approval.
- Versioned schema and validated example dataset.
- Compatibility/license matrix for engine version and plugins.
- Clean checkout → configure → build → package instructions.
- Successful build log from a clean environment.
- CI workflow result linked to the exact commit.
- Hardware profile and reproducible performance capture.
- No claim of a playable slice until a packaged build passes QA.
