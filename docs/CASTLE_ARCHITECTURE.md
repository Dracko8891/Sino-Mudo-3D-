# Castle Architecture — Spatial Design Specification

## Core rule

The castle is a three-dimensional building, not a set of 2D rooms arranged as a visual metaphor. Every navigable space must have a defined position, elevation, volume, boundary and physical connection to adjacent spaces.

## Reference material

The supplied concept image describes “A Cúpula do Sino Mudo” with 7 levels, 15 normal sectors and 15 inverted sectors, 170 normal spaces and 152 inverted spaces, 23 gates, save/warp counts shown as 16/14 and 6+6, 17 bosses, rat-route counts shown as 12+8, a dome dimension labelled 512 × 352 studs and 32 studs per level.

These are values visible in the reference image, not validated dimensions or final content requirements for the new game. The image is a conceptual topology reference. It does not prove that the layout is architecturally buildable or playable in 3D.

## Spatial representation

Each room or area must store:
- Unique area ID.
- Floor/elevation index.
- Sector or region ID.
- World-space bounds.
- Ceiling height and floor elevation.
- Entrances and exits.
- Neighboring area IDs.
- Traversal type: door, arch, stair, lift, bridge, shaft, drop or secret passage.
- Access condition: open, key, ability, event or one-way.
- Visibility and streaming metadata.
- Navigation and collision validation status.

## Architectural components

The castle may contain a main keep and central hall, residential and ceremonial wings, multi-floor towers, great staircases, service stairs, libraries, chapels, galleries, courtyards, enclosed gardens, kitchens, workshops, storage rooms, dungeons, crypts, battlements, bridges, roof access, service corridors, hidden passages, vertical shafts and mechanical lifts.

Each component must fit a coherent building envelope. Tower floors must align; stairs must meet landings; bridges must connect to real openings; windows and doors must correspond to wall geometry.

## Vertical continuity

For every vertical connection, document lower and upper endpoints, floor elevations, stair/lift/ladder geometry, traversal direction, collision and navigation behavior, initial access and any progression event that changes access.

A room spanning multiple floors must be represented as a multi-storey volume, not duplicated room geometry.

## World map and player map

Maintain two related views:
1. Architectural graph: authoritative connectivity, elevations and traversal constraints for development and QA.
2. Player-facing map: simplified discovery map showing explored areas, landmarks, routes and elevation indicators.

The player-facing map must never invent a traversable connection. Unexplored rooms may be obscured, but known topology must remain consistent.

## Normal and inverted layouts

An inverted or altered castle arrangement is a possible later-game world state, not an automatic requirement. If adopted, it must be a deliberate spatial transformation or separately authored configuration with validated collision, gravity, navigation, lighting, streaming and progression. Simply flipping a flat map is insufficient.

## Build pipeline

1. Create a blockout using simple geometry.
2. Define a consistent measurement scale.
3. Validate floor heights, stair slopes, doorway widths and head clearance.
4. Build a room-to-room connectivity graph.
5. Test navigation in both directions where intended.
6. Test player camera clearance and visibility.
7. Validate landmarks and route readability.
8. Add art only after blockout passes traversal QA.
9. Profile streaming and performance.
10. Freeze approved topology before large-scale art production.

## Required QA

No floating or disconnected staircases; no doors opening into invalid geometry; no accidental fall-through or trapped player states; no false graph connections; no progression gates that can be bypassed unintentionally; no mandatory route dependent on unclear cues; save/load must restore the player to a valid navigable location.

## Open architectural decisions

Final castle footprint and scale, number of floors and underground strata, whether an inverted configuration exists, target player movement dimensions, traversal abilities and gates, streaming cell size and room partition strategy, and whether exterior grounds are continuous or streamed regions.

These must be resolved through a measurable blockout, not guessed from the reference illustration.
