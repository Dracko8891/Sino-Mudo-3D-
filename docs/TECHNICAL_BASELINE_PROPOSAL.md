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


## 6. Current engine-version review — 2026-12-24

Epic announced Unreal Engine 5.9 as available on 2026-12-10. UE 5.9 adds expanded Python/AI workflows and an experimental web target; Epic explicitly warns that Beta/Experimental features should not be treated as production-ready. UE 5.8 was announced available on 2026-06-17, with Epic describing a focus on performance and maturing core features, and identifying several features as Production Ready. Sources: [UE 5.9 release](https://www.unrealengine.com/news/unreal-engine-5-9-is-now-available), [State of Unreal 2026 / UE 5.8](https://www.unrealengine.com/news/state-of-unreal-2026-top-news-from-the-show).

**Preliminary technical recommendation for PRJ-04 review:**
- Treat UE 5.8 as the conservative baseline candidate for the first production slice.
- Run a short compatibility spike against UE 5.9 before pinning. Adopt 5.9 only if the required plugins, project template, packaging and target hardware pass the same reproducible checks and a 5.9-specific capability is genuinely needed.
- Do not base the game's browser delivery plan on UE 5.9's experimental web target. Keep the current Three.js browser viewer as a separate lightweight preview until Epic's web target is production-ready and validated for this project.
- Do not select experimental plugins or AI-generated asset workflows as production dependencies without independent stability, licensing and export checks.

This is an engineering recommendation, not the PRJ-04 formal sign-off or CEO approval.

## 7. Hardware planning reference

Epic's current UE5 hardware documentation recommends Windows 11, 32 GB system RAM, 8 GB or more graphics RAM and a DirectX 12-compatible GPU. Epic also notes that 12–16 CPU cores are a practical local compilation baseline when not using distributed build acceleration. Source: [Epic — Hardware and Software Specifications](https://dev.epicgames.com/documentation/unreal-engine/hardware-and-software-specifications-for-unreal-engine).

These are development-workstation recommendations, not guaranteed minimum requirements for the finished game. ENG-03 must profile the actual slice and propose separate minimum player hardware and development hardware. No performance target is approved yet.


## 8. PRJ-04 review package

The consolidated technical review is maintained in [TECHNICAL_ARCHITECTURE_REVIEW.md](TECHNICAL_ARCHITECTURE_REVIEW.md). It defines the proposed world-data flow, runtime module boundaries, importer contract, build gates, hardware-profile separation and the remaining CEO decisions. It is prepared for review only and is not an approval record.
