# Vertical Slice QA Plan v0.1

**Status:** The test matrix remains the acceptance plan for a future final-engine vertical slice. A separate Three.js browser blockout has an automated playtest that passes; this does not constitute final-engine gameplay acceptance.

## Severity

- **Blocker:** prevents launch, progression or completion of the slice.
- **Critical:** core movement, camera, collision or combat loop is unusable.
- **High:** major feature fails with a reproducible workaround.
- **Medium:** localized defect with limited impact.
- **Low:** cosmetic or minor usability issue.

## Test matrix

| ID | Area | Preconditions | Test | Expected result | Evidence required |
|---|---|---|---|---|---|
| TRV-001 | Movement | Player build in test arena | Move in four directions and diagonals | Movement is camera-relative and bounded by collision | Capture + state log |
| TRV-002 | Collision | Arena collision enabled | Walk against walls and obstacles | Player does not pass through solid geometry | Repro steps + capture |
| CAM-001 | Camera | Player in open and constrained areas | Rotate camera near walls and corners | Camera avoids severe clipping and remains controllable | Capture |
| CAM-002 | Target lock | One valid enemy in range | Lock, unlock and switch target if supported | Correct target state; no invalid target selection | State log |
| COM-001 | Light chain | Enemy active | Enter three light inputs at valid intervals | Chain advances once per accepted input | Attack-state log |
| COM-002 | Input buffer | Attack recovery active | Press next attack inside and outside buffer window | Input is accepted only inside configured window | Timestamped log |
| COM-003 | Hit registration | Enemy within attack range | Repeat one attack against one target | One hit per attack instance unless explicitly multi-hit | Hit event IDs |
| COM-004 | Heavy attack | Enemy active | Use heavy attack | Distinct timing and response from light attack | Capture + event log |
| COM-005 | Enemy telegraph | Enemy at attack range | Observe and respond to enemy attack | Telegraph precedes active hit window | State timestamps |
| COM-006 | Dodge | Enemy telegraph active | Dodge before and during active window | Result matches configured invulnerability rules | State timestamps |
| COM-007 | Special | Resource available | Use Quiet Resonance near enemy | Correct resource cost and interruption behavior | Resource + enemy-state log |
| COM-008 | Resource boundary | Resource below required cost | Attempt special | Action is rejected without negative resource | State log |
| PRO-001 | Encounter reset | Encounter completed | Reset and repeat | Player/enemy return to documented initial state | Before/after state |
| PRO-002 | Exit | Enemy defeated | Enter exit trigger | Slice completion fires exactly once | Event log |

## Regression gates

Run the full applicable matrix after changes to:
- Player state machine or input mapping.
- Camera, collision or movement parameters.
- Attack timings, hitboxes or damage rules.
- Enemy AI or telegraph timings.
- Resource consumption or encounter reset.

## Evidence policy

A test is **not passed** because code exists or because a document describes expected behavior. Mark it passed only after execution against a build, with reproducible steps and evidence. If the target device or build is unavailable, mark it blocked or not run.

## Current verified status

- Castle graph validator: passed.
- Exploration route validator: passed.
- Exploration progression graph validator: passed.
- Main prototype and interactive playtest JavaScript syntax checks: passed.
- Browser playtest run #41 (commit `ac7e9a1`): passed traversal, world boundaries, stair ascent/descent, chapel ability gate, enemy damage, dodge, out-of-range rejection, light combo, heavy attack, resonance pulse and enemy defeat.
- Run #41 validates the browser blockout and deterministic combat test hooks only. It does not certify a final game build, Unreal integration, authored animation, production hitboxes, camera feel, controller support, save/load, accessibility, performance or human playability.

## Remaining QA gaps

- Add a human playtest pass for readability, movement feel, attack timing, camera comfort and encounter difficulty.
- Validate mobile/touch controls and narrow-screen layout.
- Validate player defeat, enemy AI behavior over repeated cycles, encounter reset and a real exit/completion trigger.
- Replace primitive combat meshes and test hooks with production character/enemy rigs, animation events, hitboxes and an authored combat state machine before treating this as a vertical slice.
- Verify the architecture and combat loop in the intended final engine. The current Three.js browser prototype is not an Unreal build.

## Experimental browser combat coverage

The separate browser playtest now contains a Guardião training enemy and deterministic test hooks for:
- Enemy telegraph and an unavoided attack reducing player health.
- Dodge timing avoiding the telegraphed attack.
- Out-of-range attack rejection.
- Three-hit light chain damage sequence.
- Heavy attack distinct damage.
- Quiet Resonance resource consumption and interruption.
- Enemy defeated terminal state.

These cases are implemented in `tests/playtest-browser.mjs`. They remain **not passed** until the GitHub Actions run for the combat branch completes successfully. A passing browser test does not certify final Unreal gameplay, animation quality, controller feel, balance or accessibility.
