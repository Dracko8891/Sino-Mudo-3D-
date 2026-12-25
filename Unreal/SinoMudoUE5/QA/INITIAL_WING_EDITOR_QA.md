# UE 5.9 — Initial Wing QA Protocol

Status: **pending local Unreal Editor verification**  
Scope: native C++ greybox for the entrance wing, ground floor, upper galleries and main stair.  
Source of truth: `world/initial-wing.json`. Coordinates are provisional metres; Unreal uses centimetres.

## Evidence boundary

The GitHub workflow validates source contracts and repository structure. It does not launch Unreal, compile the module, create the map, simulate a Character capsule, or prove that a player can traverse the architecture. Record those as pending until the checks below are performed in UE 5.9.

## 1. Safe setup

1. Confirm the editor executable is under the installed UE 5.9 root.
2. Open `Unreal/SinoMudoUE5/SinoMudo.uproject`.
3. Let Unreal generate project files and compile the Editor target. Do not delete `Intermediate`, `Binaries`, or `Saved` as a troubleshooting shortcut.
4. If compilation fails, preserve the complete first failing log in `Saved/BuildLogs`; fix the first compiler error before interpreting later cascading errors.
5. In the Editor, enable the Python Editor Script Plugin if it is not already enabled, restart if requested, then run `Scripts/create_initial_wing.py` from the Output Log Python execution workflow.
6. Confirm the script creates `/Game/Maps/L_SinoMudo_InitialWing`. It intentionally refuses to overwrite an existing level.

## 2. Structural inspection before Play

- [ ] Map exists and is saved.
- [ ] Exactly one `SM_InitialWing_Blockout` actor exists.
- [ ] `PlayerStart_Entrance` exists at the entrance side, facing toward the interior.
- [ ] Directional and Sky lights exist; no missing-class warnings.
- [ ] Ground-floor entrance, great hall, chapel, west library and east arsenal are visible.
- [ ] Upper west/east galleries and north/south crosswalks are present.
- [ ] The east upper gallery retains the stairwell void; the landing is only a local bridge at the stair exit.
- [ ] The main stair contains 29 separate tread components.
- [ ] No generated floor plate visibly fills the stairwell opening.

## 3. Character and traversal test

Use Play-in-Editor. Record each result separately; do not mark a test as passed from source inspection alone.

| ID | Test | Expected result |
|---|---|---|
| P01 | Spawn at PlayerStart | Character appears at entrance, not inside a wall or below floor |
| P02 | W/A/S/D | Character moves relative to camera yaw; no input axis is reversed |
| P03 | Mouse look | Camera rotates smoothly and remains attached to character |
| P04 | Jump | Jump starts and lands on the same floor without persistent bouncing |
| T01 | Entrance → great hall | Walkable threshold, no invisible wall |
| T02 | Great hall → library | West archway is traversable |
| T03 | Great hall → arsenal | East archway is traversable |
| T04 | Arsenal → stair foot | Stair foot is reachable without jumping |
| T05 | Ascend main stair | Capsule climbs all 29 risers without snagging, falling through, or auto-teleporting |
| T06 | Stair → upper east landing | Character reaches the upper floor and can stop safely on the landing |
| T07 | Upper landing → east gallery | Walkable route exists around the void |
| T08 | Upper gallery → stair → arsenal | Reverse traversal succeeds |
| T09 | Upper crosswalks | North and south crosswalks are connected to their intended galleries |
| T10 | Fall/edge behavior | Open stairwell behaves as a real opening; character does not stand on invisible floor |

### Stair-specific measurements to observe

- 29 risers across a provisional 5.0 m floor-to-floor height.
- Nominal riser: approximately 17.24 cm.
- Nominal tread depth: 30 cm.
- Nominal clear stair width: 2.70 m.
- The upper landing must meet the final tread without covering the remaining opening.

These are design dimensions, not proof of comfortable or compliant real-world stairs. The current geometry is a game blockout and must be adjusted based on capsule traversal, camera clearance and level-design needs.

## 4. Performance and stability

- [ ] Run at the lowest practical editor viewport quality on the Intel UHD 630 test machine.
- [ ] Observe whether the editor remains responsive while viewing both floors.
- [ ] Check Output Log for repeated collision, missing asset or construction-script warnings.
- [ ] Reopen the saved map and confirm generated geometry persists.
- [ ] Restart the Editor and repeat P01, T05, T06 and T08.

Do not add Lumen, Nanite, high-resolution textures or heavy post-processing to this baseline. The target test hardware is an Intel i5-8400 with 16 GB RAM and Intel UHD Graphics 630.

## 5. Evidence record

Copy this block into the PR when testing:

```text
Engine version:
Editor target build: PASS / FAIL
Map generated and reopened: PASS / FAIL
P01–P04:
T01–T10:
Output Log warnings:
Approximate editor responsiveness:
Build log path:
Screenshots:
Playtest capture:
Known defects:
```

A failed test must include the exact step, expected result, observed result and a screenshot or log where possible. Keep the PR in draft until Editor compilation and traversal are both verified.
