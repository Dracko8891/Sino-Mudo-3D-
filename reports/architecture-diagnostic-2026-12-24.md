# Architecture Diagnostic Report — 2026-12-24

**Source graph:** `world/initial-wing.json` (schema 1.0, `scale_status: provisional`)  
**Diagnostic:** `tests/validate-architecture.mjs`  
**CI evidence:** GitHub Actions run [#57](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51617242767), PR #16 merge ref `678d1bfd28baea8d48823478be1e922ba9612475`.  
**Result:** diagnostic executed successfully; architecture status remains **BLOCKED**.

## 1. Vertical overlap findings

The following are arithmetic results derived from the provisional room bounds and clear heights. They are not surveyed or approved architectural measurements.

| Lower room | Upper room / floor | Lower declared clear top | Upper floor elevation | Plan overlap |
|---|---|---:|---:|---:|
| entrance_vestibule | crosswalk_south | +9.50 m | +5.00 m | 40.00 m² |
| chapel_north | crosswalk_north | +9.50 m | +5.00 m | 40.00 m² |
| library_west | gallery_west | +9.50 m | +5.00 m | 240.00 m² |
| arsenal_east | gallery_east | +9.50 m | +5.00 m | 240.00 m² |

The graph does not yet declare explicit room volume classes or dimensioned floor voids sufficient to resolve these intersections. No room dimensions or classifications were changed by this diagnostic.

## 2. Portal findings

All nine connections currently store an X/Z portal center but lack both positive clear width and clear height:

- `entry_to_hall`
- `hall_to_chapel`
- `hall_to_library`
- `hall_to_arsenal`
- `main_stair`
- `north_gallery_west`
- `north_gallery_east`
- `south_gallery_west`
- `south_gallery_east`

These values must come from the approved wall/door schedule and player-clearance assumptions. The checker does not invent them.

## 3. Stair findings

The main stair's declared arithmetic rise remains internally consistent: 29 risers × 0.172413793 m = 5.00 m. The graph still lacks measured positive values for:

- Bottom landing length.
- Top landing length.
- Head clearance.

This confirms arithmetic consistency only. It does not establish safe or buildable geometry, collision clearance or final-engine traversal.

## 4. CI execution

Run #57 completed successfully. The job passed:
- Prototype JavaScript syntax.
- Architecture diagnostic script syntax.
- JSON parsing of the world schema.
- Existing castle graph structure and reachability validator.
- Report-only physical architecture diagnostic.

The diagnostic printed **16 blockers**: 4 vertical overlaps, 9 portal dimension omissions and 3 stair clearance/landing omissions. Its exit code is intentionally non-failing in report-only mode. Use `node tests/validate-architecture.mjs --strict` to make these blockers fail a local/CI gate after the design baseline is ready.

## 5. Required closure evidence

1. Approved room volume classifications and dimensioned floor/void plans.
2. Dimensioned plan plus two orthogonal sections on one datum.
3. Portal schedule with clear width, height, sill and orientation.
4. Stair schedule with landing geometry and head clearance.
5. Updated source graph and a clean strict diagnostic.
6. Independent review and final-engine traversal evidence after an approved build exists.

**Decision boundary:** the diagnostic identifies conflicts; it does not choose between single-height rooms, double-height rooms or altered gallery footprints. CEO/design approval remains required for any material spatial change.


## Schema conformance update

After the initial diagnostic report, the schema validator was upgraded from JSON parsing to strict Ajv validation. Actions run [#64](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51617709180) passed graph-vs-schema validation, structural graph validation and the physical diagnostic. The diagnostic still reports the same 16 physical blockers. No source geometry was changed.


## Interactive visualization companion

The read-only 3D companion is `prototype/architecture-diagnostic.html`. It renders the graph's current provisional lower volumes, upper floor reference planes, calculated intersection volumes and portal center points. It deliberately does not invent portal sizes, floor thickness or stair landings. Its JavaScript syntax passed Actions run [#69](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51618189068). No browser runtime visual review is claimed.
