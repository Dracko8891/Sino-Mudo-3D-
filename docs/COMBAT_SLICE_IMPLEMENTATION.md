# Combat slice implementation — source prototype

## Scope implemented

This increment takes the first small part of docs/VERTICAL_SLICE_SPEC.md from design into Unreal C++ source without requiring a local Engine build.

### Player controls

- Left Mouse Button: light attack. Consecutive presses advance a three-step damage sequence.
- Right Mouse Button: heavy attack.
- Left Shift: directional dodge. If there is no movement input, dodge uses the character's forward direction.
- E, Q, R, movement, mouse look and jump retain their existing mappings.

The player attacks use a forward-centered sphere overlap and unique attack-instance IDs. Each target's combat component rejects duplicate hits from the same attack instance.

### Reusable combat component

USinoMudoCombatComponent provides:
- bounded positive damage validation;
- current and maximum health;
- a bounded recent attack-ID history to reject duplicate hit registration;
- timed invulnerability, capped at two seconds;
- a one-way defeated state and health/defeat delegates.

The component does not yet implement damage types, stagger, knockback, healing, save persistence or multiplayer replication.

### Optional Arsenal Warden

The initial-wing generator places one primitive-mesh Warden in the east Arsenal. Its states are:

1. Observing
2. Approaching
3. Telegraphing
4. Recovering
5. Defeated

The Warden uses collision-swept direct movement toward the player, starts a visible/logged telegraph at close range, then performs one committed proximity strike. The player can avoid the strike by leaving its radius or using dodge invulnerability. Its health is independent from the player's.

The encounter is optional: it does not close a passage, grant a required ability or block the main exploration route.

## Explicit limitations

- The Warden does not use NavMesh pathfinding; direct movement can stall on geometry.
- No dedicated arena bounds, target lock, formal player combat state machine, input buffering, hit reaction, animation montage, enemy health bar, player health HUD, sound or VFX are included yet.
- The light chain is a three-step input/damage sequence, not an animation-timed combo system.
- The Warden's timings and damage values are provisional tuning values, not measured balance.
- The generator only places the actor when creating a new level. It refuses to overwrite an existing generated level.
- Static source-contract tests were added, but their execution is pending.
- No Unreal Engine 5.9 C++ compile, Editor play session, collision test or gameplay acceptance run is claimed.

## Acceptance checks for local UE 5.9

1. Generate a fresh initial-wing map and verify the Warden appears inside the Arsenal bounds.
2. Verify player attacks register only against actors with USinoMudoCombatComponent.
3. Verify one attack instance cannot damage the same target twice.
4. Verify the Warden telegraphs before its committed strike.
5. Verify Left Shift grants the configured short invulnerability window and cooldown.
6. Verify the Warden becomes non-colliding after health reaches zero.
7. Verify the Warden can be bypassed and does not block progression.
8. Record compile log, playtest evidence and any tuning changes before treating the encounter as complete.
