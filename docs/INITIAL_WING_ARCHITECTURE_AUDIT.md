# Initial Wing — Physical Architecture Audit

**Status:** audit and decision package; not architectural sign-off  
**Baseline:** `main` at review time; `world/initial-wing.json` schema 1.0  
**Accountable roles:** DES-01 (topology / level design), ART-01 (spatial blockout)  
**Escalation:** PRJ-05 (design), PRJ-03 (art), PRJ-02 (production), CEO for scope-changing decisions

## 1. Confirmed facts

- The graph declares L0 elevation 0 m and L1 elevation 5 m.
- The main stair declares 29 risers, 0.172413793 m per riser, 0.30 m tread and 2.70 m width. Its total rise is 5.0 m.
- The upper west and east galleries occupy footprints directly above the west library and east arsenal.
- The west library and east arsenal each declare 9.5 m clear height; the entrance declares 9.5 m; the great hall declares 10 m and is explicitly marked `double_height`.
- The chapel declares 9.5 m clear height, while the north upper crosswalk occupies the corresponding plan footprint at L1.
- Tower volumes are marked decorative-only, not navigable.
- Portal records currently store only X/Z center coordinates. Clear width, clear height, sill, orientation and wall-opening dimensions are not consistently represented.

## 2. Geometric conflicts and unknowns

### Critical vertical overlap
If L1 floor elevation is +5 m, a 9.5 m clear-height room at L0 occupies vertical space from 0 to +9.5 m. Where an L1 floor plate exists above that footprint, the room volume and upper floor overlap. This is a genuine data-model/geometry conflict unless the room is intentionally open to the upper volume or the declared clear height is wrong.

### Spaces requiring explicit classification
- **Great hall:** explicitly double-height; preserve the atrium void and model upper galleries as surrounding volumes, not a floor across the void.
- **Library west:** 9.5 m declared clear height under a gallery at +5 m; needs a CEO-approved single-height vs double-height decision, or a redesign of upper gallery footprint.
- **Arsenal east:** same conflict under the east gallery; also intersects the stairwell opening and stair landing geometry.
- **Entrance vestibule:** 9.5 m clear height; verify whether an upper floor actually exists above its footprint before changing it.
- **Chapel north:** 9.5 m clear height and north crosswalk at L1; determine whether this is a double-height chapel with a bridge/crosswalk over an opening or a conventional upper floor.

### Portal insufficiency
A point coordinate does not prove a traversable opening. Each portal needs width, height, sill/floor relation, wall plane/orientation, frame clearance and connected room endpoints. Dimensions must be authored from an approved scale and player capsule, not invented to satisfy a validator.

### Stair insufficiency
The arithmetic of 29 × (5/29) = 5 m is internally consistent. It does not prove a buildable stair. Landing lengths, head clearance, upper/lower arrival levels, stair pitch, handrail/edge treatment, collision capsule clearance and opening perimeter remain unverified.

## 3. Required decision package (do not silently choose)

DES-01 + ART-01 must prepare two comparable blockout options:

**Option A — Gallery over service wings**
- Keep L1 galleries above library and arsenal.
- Reclassify those lower spaces as single-height only if the measured lower clear height and floor assembly fit the available 5 m storey.
- Preserve double-height great hall.
- Define chapel/crosswalk relationship explicitly.

**Option B — Double-height wings**
- Preserve tall library and/or arsenal volumes.
- Pull back, bridge around, or remove the corresponding L1 floor plates.
- Update room bounds, floor exclusions, connectivity and routes consistently.

For each option provide plan, longitudinal and transverse sections, level datum, floor build-up assumption, room clear heights, door/portal schedule, stair/landing dimensions, opening boundaries and a side-by-side impact on playable route and visual identity.

Do not claim either option approved. The CEO decides any material change to the intended spaces or scope.

## 4. Objective acceptance evidence

- Updated source graph with schema version and explicit room volume class.
- Plan and two orthogonal sections with dimension strings and a common datum.
- No intersecting occupied room volumes, floor slabs, stair solids or portal frames.
- Every connection resolves to a physically dimensioned opening or traversal component.
- Stair lower/upper endpoints and landing elevations match adjacent floor datums.
- Automated validation for volume overlap, portal dimensions, vertical connector endpoints and graph reachability.
- Review screenshots or exported drawings linked to the PR.
- QA marks browser/engine traversal as not run until an executable build exists.

## 5. Stop conditions

No final architectural sign-off while room volumes overlap, portal dimensions are missing, or stair landings/head clearance are unverified. A graph validator passing is not proof of architectural buildability.


## Interactive diagnostic companion — 2026-12-24

A read-only 3D diagnostic viewer is available at `prototype/architecture-diagnostic.html`. It reads the existing JSON graph, shows declared lower room volumes, upper floor planes, computed intersections and portal center points, and allows room selection for data inspection. It preserves the east gallery stairwell exclusion. It does not add dimensions, choose between Option A/B or replace dimensioned plans and sections. Its module syntax passed Actions run #69; runtime visual acceptance remains pending.
