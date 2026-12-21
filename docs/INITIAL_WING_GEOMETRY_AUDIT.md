# Initial Wing — Geometry Audit v0.1

**Audit basis:** source inspection of `prototype/index.html` and `world/initial-wing.json`.
**Status:** Static code audit only. No browser measurement, collision simulation or human-scale validation was performed.
**Decision:** Do not approve the current blockout as a physically validated floor plan.

## Verified source facts

- The visual blockout defines two floor elevations: approximately 0 m and 5 m.
- The architectural graph defines 9 logical rooms and 9 connections.
- The stair is authored with 29 risers, 0.30 m tread, 2.7 m width and 5.0 m total rise.
- The upper east gallery is split into floor meshes around a stairwell opening.
- Both towers are explicitly decorative-only in the world graph.
- The external shell is an open-top blockout; no roof or complete ceiling system is modeled.

## Findings

### A-01 — Clear-height conflict under upper galleries
**Severity:** Blocker for architectural sign-off.
The graph assigns 9.5 m clear height to the west library, east arsenal and entrance/chapel areas, while upper gallery floor geometry is placed at about 5.0 m directly above parts of those spaces. Those values cannot both describe the same enclosed room volume. The great hall is explicitly double-height, but the other overlapping spaces are not consistently classified.

**Required correction:** Decide which lower rooms are double-height, which are single-height beneath an upper floor, and where the upper floor is absent. Update room volumes, floor plates and wall elevations together. Do not silently change the 9.5 m values without a design decision.

### A-02 — Wall height does not match documented clear heights
**Severity:** High.
The principal external walls are 9.0 m high, while several room records declare 9.5 m and the great hall 10.0 m clear height. Wall top elevations, ceiling/roof strategy and room clear-height definitions are not reconciled.

**Required correction:** Establish whether clear height is measured floor-to-ceiling, floor-to-wall-top or floor-to-underside-of-structure. Then align the model and data.

### A-03 — Stair landing and traversal not physically validated
**Severity:** High.
The stair dimensions are internally consistent in the graph's rise calculation, but the current source has no player collision, navigation mesh, handrails or traversal test. The stair's lower/upper approach and clearance cannot be called validated from a mesh alone.

**Required correction:** Add explicit lower and upper landing bounds, head clearance, edge protection and traversal collision. Test ascending and descending with a player capsule.

### A-04 — Passage widths are represented implicitly
**Severity:** High.
Several connections are represented by gaps between wall segments rather than explicit door/arch geometry with a measured clear width and height. The graph stores portal center coordinates but not portal dimensions.

**Required correction:** Add width, height, sill/floor elevation and opening orientation to each connection, then validate each opening against adjacent room bounds and wall geometry.

### A-05 — Tower circulation is not implemented
**Severity:** Medium.
The towers have two floor plates and visible shells, but their graph landmarks are marked decorative-only. There are no internal stairs, doors or navigable tower rooms.

**Required correction:** Keep them decorative in player-facing documentation until internal circulation and graph nodes are authored.

### A-06 — Roof and upper boundary are undefined
**Severity:** Medium.
The blockout has no roof, ceiling closure or rain/weather boundary. This is acceptable for a greybox, but not for a final architectural sign-off.

**Required correction:** Define the roof/ceiling system and whether the central hall remains open to a higher roof volume.

## Acceptance decision

**Not approved for physical sign-off.** The blockout is suitable as a visual topology prototype only. The critical next task is to reconcile room clear heights with the upper-floor plates before adding architectural detail or committing to player collision.

## Evidence limits

This report is derived from authored source values and geometry construction. It does not claim a measured real-world castle design, engineering certification, code compliance or successful gameplay traversal.
