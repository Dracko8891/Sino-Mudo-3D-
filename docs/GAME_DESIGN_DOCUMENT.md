# Game Design Document — Sino Mudo 3D

**Version:** 0.1 — concept baseline  
**Status:** pre-production; decisions remain subject to prototype validation.

## High concept

An original third-person gothic action RPG. The player explores a vast, interconnected castle whose architecture behaves like a real building. Combat rewards timing, spacing, defensive reading and deliberate combo construction. RPG systems let the player shape their approach through weapons, equipment, items and abilities.

## Player experience goals

- Feel the scale and history of a monumental castle.
- Understand where rooms sit in relation to one another.
- Discover routes through observation, keys, tools and acquired abilities.
- Feel control and feedback during combat.
- Earn meaningful upgrades that change combat options and exploration.
- Navigate without relying on a flat minimap as the only source of spatial understanding.

## Camera and movement

Third-person camera with adjustable follow distance and sensitivity. The controller must support walking, running, controlled directional movement, stable stair and slope traversal, ladders or lifts where justified, optional lock-on and camera collision handling in narrow corridors.

## Combat direction

The target is expressive, technical action, not a direct recreation of another game's move list.

Core design goals:
- Distinct attack families with clear startup, active and recovery phases.
- Combo links governed by input timing and move rules.
- Dodge or evade with consistent rules, if used.
- Defensive actions such as guard, parry or counter only where they can be clearly taught and fairly tested.
- Enemy telegraphs that communicate threat and timing.
- Hit reactions, stagger and launch states with explicit limits.
- Resource costs and cooldowns for powerful abilities.
- Animation cancellation rules documented per action.
- Accessibility options for input timing, camera shake and lock-on behavior.

The first combat prototype should contain a small, coherent move set rather than a large unbalanced catalogue.

## RPG systems

### Attributes
Candidate attributes: vitality, strength, dexterity, arcane power and resistance. Final names, formulas and scaling remain undecided until a progression prototype exists.

### Equipment
Candidate slots: main equipment, secondary tool, armor, accessory and relic. Each item needs original identity, readable statistics, requirements where applicable, upgrade rules, inventory comparison and save/load persistence.

### Items
Consumables, keys, quest objects, crafting materials and lore objects. Key items should communicate which kinds of barriers they affect without exposing every secret.

### Skills
Skills may affect combat, traversal or utility. Unlocking a skill should create a meaningful choice or open a clearly designed route.

## Exploration structure

Use a connected-world model:
- Hubs and landmark rooms.
- Loops that reconnect to known spaces.
- Shortcuts that reduce backtracking.
- Ability-gated barriers.
- Optional secrets and reward rooms.
- Vertical connections between floors.
- Distinct visual and acoustic identity per region.

The map should represent physical adjacency and elevation. It must not imply a connection where no traversable physical route exists.

## Enemy and boss design

Every enemy specification must include role, intended encounter context, perception and engagement rules, readable attack telegraphs, movement constraints, damage and resistance model, counterplay, animation/audio requirements and QA cases.

Bosses should test skills taught by the surrounding region. Avoid unreadable attacks or unavoidable damage.

## Narrative and setting

Create original characters, factions, family histories, locations and plot events. The setting may draw from public-domain vampire folklore, Transylvanian legends and historical gothic motifs.

Do not use protected franchise characters, distinctive franchise identifiers, plot sequences, dialogue, maps or signature designs. Historical names and folklore must be researched and transformed into an original fictional context.

## Accessibility and usability

Remappable controls, adjustable camera sensitivity, subtitles, separate dialogue/audio sliders, readable UI scaling, optional lock-on assistance, clear status indicators, save feedback, and options for camera shake and visual effects intensity.

## First vertical-slice success criteria

A new tester can orient themselves in a two-floor castle wing, traverse between floors through a physically valid route, recognize and revisit a landmark, open and understand a shortcut, fight a basic enemy using at least two meaningful options, obtain an item or ability that changes access or combat, save/reload with progression retained, and complete the slice without critical traversal or progression defects.


## Original visual and animation direction

The game uses a **gothic-acoustic** visual identity: basalt, cold slate, oxidized copper, aged brass and restrained teal resonance. The protagonist is currently codenamed **O Afinador**, a traveler with an asymmetrical slate coat and a three-ring resonance instrument on the left forearm. The original character rig, animation states and art constraints are defined in:
- `docs/VISUAL_IDENTITY_BIBLE.md`
- `docs/CHARACTER_ANIMATION_SPEC.md`

The current C++ character uses engine primitive meshes with procedural preview movement only. It is not the final model or skeletal animation system.
