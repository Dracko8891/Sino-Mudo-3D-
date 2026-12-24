# Technical Architecture Review — PRJ-04 Decision Package

**Status:** prepared for independent technical review; NOT APPROVED  
**Review date:** 2026-12-24  
**Scope:** first playable production slice, initial castle wing  
**Source branch:** `production/initial-wing-foundation`

## 1. Executive recommendation

Adopt an engine-independent world-data source of truth and keep the current Three.js viewer as a preview/diagnostic consumer. Do not build a second manually maintained castle graph inside engine-specific scene scripts.

For the first production target, use Windows PC as the planning candidate and Unreal Engine 5 as the provisional engine family. Keep UE 5.8 as the conservative candidate and run a controlled compatibility/build spike against UE 5.9 before pinning the exact release. These remain proposals, not CEO decisions.

Do not create or declare a production Unreal project until platform, minimum player hardware, exact engine release and project template are approved. Do not use experimental web-target functionality as a production delivery dependency.

## 2. Proposed system context

```mermaid
flowchart TD
  A["world/initial-wing.json"] --> B["JSON Schema validation"]
  B --> C["Structural graph validator"]
  B --> D["Physical geometry diagnostic"]
  A --> E["Three.js preview"]
  A --> F["Unreal import pipeline (future)"]
  F --> G["World / Room subsystem"]
  G --> H["Traversal and access"]
  G --> I["Navigation and collision"]
  H --> J["Player and camera"]
  I --> K["Independent QA"]
  J --> K
```

The graph remains authoritative for stable IDs, room bounds, level references and connection topology. The engine owns runtime collision, navigation, rendering and streaming behavior, but must preserve graph identity and report importer errors.

## 3. Data architecture

### Source data

- `world/initial-wing.json`: provisional room and connection data.
- `schemas/world-graph.schema.json`: JSON Schema draft 2020-12 contract.
- `tests/validate-world-schema.cjs`: Ajv-backed data/schema validation.
- `tests/validate-castle.mjs`: structural IDs, endpoints, level transitions and reachability.
- `tests/validate-architecture.mjs`: physical volume, portal and stair completeness diagnostics.

### Required runtime concepts

| Domain | Responsibility | Must not own |
|---|---|---|
| World identity | Stable room/portal/connector IDs | Render mesh identity |
| Room geometry | Level datum, bounds, vertical volume, openings | Engine-specific collision mesh |
| Traversal | Connector type, endpoints, dimensions, access | Character animation state |
| Progression | Requirements, flags, unlock state | Physical portal dimensions |
| Navigation | Runtime nav/collision validation | Authoritative room topology |
| Streaming | Runtime visibility/streaming groups | Design-time room identity |
| Save | Versioned player/world state and migration | Static architecture dimensions |
| QA | Reproducible evidence tied to commit/build | Self-acceptance by implementers |

### Importer contract

The eventual Unreal importer must:
1. Parse a declared schema version.
2. Preserve stable IDs in generated assets/actors.
3. Convert meters to engine units in one controlled boundary.
4. Reject unknown required fields and report optional unsupported fields.
5. Produce an import report with counts, warnings and rejected records.
6. Be deterministic: same source graph and importer version produce the same logical world.
7. Never rewrite the source JSON as a side effect.

## 4. Runtime module boundaries

- **WorldData:** parsing, schema versioning, IDs and migrations.
- **WorldRuntime:** room registry, portal registry, connector registry and world-state queries.
- **Traversal:** stairs, ramps, doors and other traversal components.
- **Character:** movement, camera, interaction and input.
- **Progression:** access requirements, flags and unlock conditions.
- **Navigation:** collision, navigation validation and route diagnostics.
- **Streaming:** room/region visibility and load boundaries.
- **Save:** versioned persistence and safe restore.
- **UI:** map, status and interaction feedback.
- **Diagnostics:** structured logs and reproducible QA telemetry.

Avoid a single monolithic Blueprint or actor owning all room connectivity, player state and progression.

## 5. Engine/platform decision matrix

| Option | Advantages | Risks | Current disposition |
|---|---|---|---|
| Unreal Engine 5.8 + Windows PC | Conservative production candidate; aligns with existing provisional engine direction | Still requires plugin, build and hardware spike | Preferred candidate, not approved |
| Unreal Engine 5.9 + Windows PC | Newer toolchain and capabilities | Experimental features must not become dependencies without proof | Compare in a bounded spike |
| Three.js only | Fast browser iteration and low setup burden | Does not prove final-engine performance, collision or packaging | Keep as preview/test harness, not assumed final engine |

### Proposed technical gates

- Verify a clean project creation and package in the selected engine.
- Verify source control and LFS policy with a small representative asset.
- Verify data import, stable IDs and deterministic reimport.
- Verify player movement, collision and stair traversal in a graybox.
- Verify a clean packaged development build on the approved target.
- Record frame-time, memory and streaming evidence on named hardware.

## 6. Build and repository policy

- Keep generated engine caches and local intermediates out of Git.
- Review binary asset size and licensing before enabling Git LFS broadly.
- Pin the engine version and third-party dependencies only after compatibility review.
- Require clean checkout → configure → build → package instructions.
- Keep CI diagnostics separate from final-engine build acceptance.
- Do not store secrets, personal data or machine-specific paths in the repository.

## 7. Performance and hardware

Epic's published UE5 development-workstation guidance recommends Windows 11, 32 GB RAM, at least 8 GB graphics memory and notes 12–16 CPU cores as practical for local compilation without distributed build acceleration. These are workstation recommendations, not finished-game minimum player requirements.

The project must define two separate profiles:
1. **Development workstation:** editor, shader compilation, asset import and local packaging.
2. **Minimum player target:** packaged runtime, resolution, frame-time budget and memory budget.

No FPS, memory ceiling or minimum GPU is approved yet. A remote build runner can reduce local compilation pressure, but it does not remove the need to profile the packaged game on the approved player hardware.

## 8. Current acceptance status

| Area | Status | Evidence / blocker |
|---|---|---|
| Engine-independent schema | Implemented as proposal | Schema + Ajv validator; PR CI pending latest run |
| Structural graph validation | Existing check passes | 9 rooms, 9 connections, 9 reachable |
| Physical architecture | BLOCKED | 4 overlaps, 9 incomplete portals, 3 stair fields missing |
| Three.js preview | Experimental | Existing prototype only |
| Unreal project | NOT STARTED | Engine/platform/template not approved |
| Unreal importer | NOT STARTED | Requires approved schema and engine baseline |
| Packaged build | NOT RUN | No Unreal project/build |
| Final-engine QA | NOT RUN | No reproducible target build |

## 9. Decisions required before implementation lock

1. **Platform:** approve Windows PC as the first development/release target or replace it.
2. **Player hardware:** define minimum CPU/GPU/RAM and target resolution/frame rate.
3. **Engine:** approve UE 5.8, UE 5.9 after spike, or another supported option.
4. **Template/input:** approve project template and initial input/device scope.
5. **Architecture:** approve the physical classification and dimensioned wing design before the graph is frozen.

## 10. Review conclusion

The proposed architecture is suitable as a controlled foundation for a small vertical slice, provided the data contract and physical geometry are approved before engine implementation. The most important risk is not rendering technology; it is encoding unresolved geometry into a permanent engine project and then paying to rebuild it.

**PRJ-04 recommendation:** accept the engine-independent data approach in principle; keep Windows PC and UE 5.8 provisional; require a UE 5.9 comparison spike; block production Unreal implementation until the CEO decisions and physical architecture sign-off are recorded.

This document is a review package, not a signed technical approval. No Unreal implementation, packaged build or playable final-engine slice is claimed.
