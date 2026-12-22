# Vertical Slice Specification — Combat and Traversal v0.1

**Status:** Design baseline with a partial Three.js browser combat sandbox. This is not an Unreal implementation or an accepted vertical slice.
**Scope:** One playable character, one test chamber, one basic enemy archetype, one traversal route and one short encounter.
**Platform:** Not locked. Input actions are abstract and must be mapped to keyboard/controller/touch only after the target platform is approved.

## 1. Product intent

Build an original third-person action-combat prototype with responsive movement, readable enemy telegraphs, deliberate dodge timing and short attack chains. The target is expressive action combat, not a recreation of another game's animation, character, interface, move names or encounter choreography.

The first slice proves the control loop and readability. It does not attempt to prove the full RPG, equipment, skill tree or metroidvania progression systems.

## 2. Test environment

Use a dedicated greybox arena connected to a short section of the initial castle wing.

Required geometry:
- Flat combat floor with measured bounds and collision.
- One entrance and one exit, both physically represented.
- One low obstacle and one simple elevation change.
- Clear camera space around the player and enemy.
- No pits or lethal environmental hazards in the first combat test.

The existing Three.js castle viewer is an architectural reference only. It is not a gameplay collision environment.

## 3. Player controller

Required states:
- Idle
- Move
- Start/stop transition
- Dodge
- Ground attack
- Airborne (optional for first implementation)
- Hit reaction
- Knockdown/recovery (only if required by the chosen damage model)
- Defeated

Required behavior:
- Camera-relative movement.
- Smooth facing toward movement direction outside attacks.
- Optional target lock, with explicit lock/unlock and target switching.
- Dodge with a defined invulnerability window only if the implementation can test it reliably.
- Input buffering for the next attack during a configurable portion of the current attack.
- No movement through walls, floors or closed gates.
- Animation root motion versus code-driven movement must be selected and documented before implementation; do not mix both implicitly.

## 4. Initial combat kit

All timings below are **starting tuning values**, not measured performance or final balance.

| Action | Initial behavior | Tuning parameters |
|---|---|---|
| Light chain | Three grounded strikes; each has a distinct animation and hit window | startup, active, recovery, damage, hit-stun |
| Heavy attack | One slower strike with stronger hit reaction | startup, active, recovery, damage, guard pressure |
| Dodge | Directional evasive movement | duration, recovery, cooldown, invulnerability window |
| Special: Quiet Resonance | Short-range pulse that interrupts a nearby enemy and consumes a limited resource | radius, startup, recovery, resource cost, interrupt strength |
| Jump | Basic jump for traversal; aerial combat can be deferred | impulse, gravity, air control |

No numeric damage, frame count or resource economy is locked until the first implementation can be played and measured.

## 5. Combat state rules

- A hit can register only during the attack's active window.
- Each attack instance can hit a given target at most once unless a multi-hit action explicitly declares otherwise.
- Recovery cannot be cancelled by arbitrary inputs. Only documented cancel windows may accept dodge or the next chain input.
- A target's hit reaction must not allow repeated damage from one attack event.
- Dodge invulnerability, if enabled, must be bounded and visible in debug data.
- Enemy telegraphs must communicate the attack before its active window.
- Damage, stagger and interruption are separate concepts; do not treat every hit as a guaranteed stun.
- Target lock must not snap the camera through geometry or select an unreachable target.

## 6. First enemy archetype: Castle Warden

An original, non-boss training enemy used to validate the combat loop.

Behavior states:
1. Idle / observe.
2. Approach within a configurable range.
3. Telegraph a single committed attack.
4. Execute the attack.
5. Recover.
6. React to hit or interruption.
7. Return to observe or become defeated.

The first enemy must have one clearly telegraphed close-range attack. Additional attacks, ranged behavior, group tactics and advanced AI are out of scope.

## 7. First encounter acceptance

The slice is acceptable only when a tester can:
- Enter the arena and move without camera or collision faults.
- Lock and unlock the enemy, if target lock is included.
- Complete the light chain without dropped or duplicated inputs.
- Use heavy attack and see its distinct response.
- Dodge the telegraphed enemy attack and understand whether the dodge succeeded.
- Interrupt the enemy with Quiet Resonance and observe resource consumption.
- Defeat the enemy and reach the exit.
- Repeat the encounter after reset with consistent results.

## 8. Required debug instrumentation

Expose, at minimum:
- Current player state and enemy state.
- Current attack ID and phase (startup / active / recovery).
- Buffered input and remaining buffer time.
- Target ID and lock state.
- Hit events with attacker, target and attack instance ID.
- Dodge state and invulnerability state.
- Player/enemy health and special-resource values.

Debug output is for verification and may be hidden in release builds.

## 9. Implementation order

1. Greybox arena and collision.
2. Camera and movement.
3. Enemy target selection and optional lock-on.
4. Player state machine and input buffering.
5. Light chain and hit registration.
6. Enemy telegraph, attack and recovery.
7. Dodge and its testable timing.
8. Heavy attack and Quiet Resonance.
9. UI/debug instrumentation.
10. Repeatable QA pass and recorded evidence.

## 10. Out of scope for this slice

- Full castle exploration and metroidvania gates.
- Inventory, loot, crafting and equipment.
- Skill tree and character progression.
- Boss encounters and multiple enemy groups.
- Final animation, VFX, audio and polished environments.
- Save/load and persistent campaign progression.
- Final platform performance claims.

## 11. Open technical decisions

- Engine and exact version.
- Target platform and minimum hardware.
- Character movement model: root motion or code-driven.
- Camera collision and lock-on policy.
- Animation source and licensing.
- Whether aerial combat belongs in the first slice.

These decisions must be recorded before implementation. No Unreal project or playable build is implied by this document.
