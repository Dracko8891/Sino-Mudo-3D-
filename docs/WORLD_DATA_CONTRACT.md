# World Data Contract — Sino Mudo 3D

**Status:** schema and validation proposal; the current castle graph is still provisional.  
**Source of truth:** `world/initial-wing.json`, subject to architecture sign-off.  
**Schema:** `schemas/world-graph.schema.json`.

## Purpose

Keep room topology, physical dimensions and progression rules independent from the rendering engine. Three.js is a preview consumer; Unreal (if approved) must import the same reviewed data rather than maintain a competing hand-edited map.

All spatial dimensions use meters. Coordinates and floor elevations must share one declared datum. No portal, floor thickness, clear height, stair clearance or player clearance may be fabricated to satisfy a test.

## Data domains

- **Level:** stable ID, elevation and eventually measured floor build-up/datum status.
- **Room:** stable ID, level, horizontal bounds, clear height, volume classification and approval status.
- **Portal:** center/plane plus clear width, clear height, sill and orientation. A point coordinate alone is not a traversable opening.
- **Connector:** stair, ramp, lift, ladder, bridge or shaft with explicit endpoints and geometry.
- **Access:** optional progression condition expressed as data, not scattered scene-specific logic.
- **Validation:** physical geometry, reachability, collision/navigation and approval are separate states.

## Volume semantics

| Class | Meaning |
|---|---|
| `single_height` | Occupied room volume ends below the next floor assembly. |
| `double_height` | Room intentionally spans more than one storey; overlapping upper floor must contain a corresponding opening. |
| `atrium` | Shared open volume connecting multiple levels; floor void boundaries must be explicit. |
| `open_to_above` | Room has no covering slab in the declared upper footprint. |
| `unknown` | Classification has not been decided; never treated as approved. |

A room's `clear_height` is measured from its level datum to the lowest obstruction defining usable clear height. It is not automatically equal to wall height or total exterior height.

## Validation layers

1. **Structural:** unique IDs, valid level references, finite bounds, valid endpoints and graph reachability.
2. **Physical:** room-volume vs upper-floor intersections, floor openings, portal dimensions, stair endpoints, landings and head clearance.
3. **Engine:** imported transforms, collision, navigation, camera and runtime traversal.
4. **Acceptance:** independent QA against an identified reproducible build.

Run the current structural validator and architecture diagnostic with Node.js:

```sh
node tests/validate-castle.mjs
node tests/validate-architecture.mjs
node tests/validate-architecture.mjs --strict
```

The architecture diagnostic is intentionally report-only by default so the known unresolved geometry is visible without pretending that the current design is approved. `--strict` returns a failing exit code while blockers remain and is the intended CI gate after the baseline data is ready to be enforced.

## Current diagnostic boundary

The checker detects vertical volume intersections between rooms on different levels and missing portal/stair measurements. It does not replace CAD/BIM review, a dimensioned section, collision simulation or human traversal. It does not decide whether a space should become single-height or double-height.

## Change control

- Never change `world/initial-wing.json` to make a validator green without an approved dimensioned plan and sections.
- Any material change to room classification, floor footprint, stair route or player access requires a design review.
- Schema changes require a version bump or a documented migration.
- Engine importers must preserve stable IDs and report rejected or unmapped fields.
- QA acceptance must cite the exact source graph commit and target build.


## JSON Schema enforcement

The pull-request workflow installs the pinned Ajv 8.17.1 validator in the ephemeral CI environment and runs `tests/validate-world-schema.cjs` against the source graph. This is a CI-only development dependency; no package installation is required on a player's machine. The validator compiles the draft 2020-12 schema in strict mode and fails when the graph does not conform.


## Diagnostic visualization

`prototype/architecture-diagnostic.html` is a read-only Three.js consumer of the source graph. It visualizes declared room volumes, level floor planes, vertical intersections and portal center points. It must not write back to the graph or supply missing dimensions. The viewer's JavaScript syntax is checked in pull-request CI; runtime visual acceptance remains a separate QA task.
