# Initial Wing — Geometry Audit v0.2

**Audit basis:** source inspection of the browser prototype, world/initial-wing.json and the Unreal blockout source.  
**Status:** Static source audit only. No Unreal Editor measurement, collision simulation or human-scale validation was performed.  
**Decision:** Do not approve the current blockout as a physically validated floor plan.

## Verified source facts

- Two floor elevations: approximately 0 m and 5 m.
- The architectural graph defines 9 logical rooms and 9 connections.
- The stair is authored with 29 risers, 0.30 m tread, 2.7 m width and 5.0 m total rise.
- The upper east gallery is split around a stairwell opening.
- Both towers are decorative-only in the world graph.
- The external shell is open-top; no roof or complete ceiling system is modeled.
- The Unreal stair source now aligns the final tread center to the graph portal and adds a bounded upper landing plate.
- Automated source-contract tests cover stair count, rise, portal alignment, landing bounds and player proxy declarations.

## Findings

### A-01 — Clear-height conflict under upper galleries
**Severity:** Blocker for architectural sign-off.  
The graph assigns 9.5 m clear height to the west library, east arsenal and entrance/chapel areas, while upper gallery floor geometry is placed at about 5.0 m directly above parts of those spaces. Those values cannot both describe the same enclosed room volume. The great hall is explicitly double-height, but the other overlapping spaces are not consistently classified.

**Required correction:** Decide which lower rooms are double-height, which are single-height beneath an upper floor, and where the upper floor is absent. Update room volumes, floor plates and wall elevations together. Do not silently change the 9.5 m values.

### A-02 — Wall height does not match documented clear heights
**Severity:** High.  
The principal external walls are 9.0 m high, while several room records declare 9.5 m and the great hall 10.0 m clear height. Wall top elevations, ceiling strategy and room clear-height definitions are not reconciled.

**Required correction:** Establish whether clear height is measured floor-to-ceiling, floor-to-wall-top or floor-to-underside-of-structure. Then align the model and data.

### A-03 — Stair landing and traversal not physically validated
**Severity:** High.  
The source-level stair endpoint and upper landing are now aligned to the graph portal. The landing occupies only the south edge of the opening, leaving the remaining void unfilled. Automated tests confirm those source dimensions.

**Remaining work:** Test player-capsule clearance, stair collision, head clearance, edge protection and ascent/descent in Unreal Editor. The source has no handrails or navigation mesh. A passing source test is not a physical traversal result.

### A-04 — Passage widths are represented implicitly
**Severity:** High.  
Several connections are represented by gaps between wall segments rather than explicit door/arch geometry with measured clear width and height. The graph stores portal centers but not portal dimensions.

**Required correction:** Add width, height, sill/floor elevation and opening orientation to each connection, then validate each opening against adjacent room bounds and wall geometry.

### A-05 — Tower circulation is not implemented
**Severity:** Medium.  
The towers have floor plates and visible shells, but their graph landmarks are decorative-only. There are no internal stairs, doors or navigable tower rooms.

**Required correction:** Keep them decorative until internal circulation and graph nodes are authored.

### A-06 — Roof and upper boundary are undefined
**Severity:** Medium.  
The blockout has no roof, ceiling closure or rain/weather boundary. This is acceptable for a greybox, but not for final architectural sign-off.

**Required correction:** Define the roof/ceiling system and whether the central hall remains open to a higher roof volume.

## Acceptance decision

**Not approved for physical sign-off.** The blockout remains a visual topology prototype. The next architectural priority is to reconcile room clear heights with upper-floor plates before adding detail or committing to final collision.

## Evidence limits

This report is derived from authored source values and geometry construction. It does not claim a measured real-world castle design, engineering certification, code compliance or successful gameplay traversal.
