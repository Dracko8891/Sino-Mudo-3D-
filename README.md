# SINO MUDO 3D

**Codename:** Sino Mudo  
**Project type:** Original 3D gothic action RPG with interconnected-castle exploration  
**Status:** Pre-production / foundation

## Vision

Create an original third-person 3D action RPG set inside a believable, explorable gothic castle. The castle is a continuous architectural space: rooms, towers, floors, stairs, bridges, courtyards, shafts and secret passages must have coherent physical relationships.

The game combines technical action combat, RPG progression, ability-gated exploration and original gothic lore inspired by public-domain vampire folklore and Central/Eastern European legends.

## Intellectual-property boundary

This is an original project. It does not reuse protected Castlevania characters, names, dialogue, storylines, maps, art, music, UI, enemy designs or other distinctive franchise material. Existing games are references for broad genre-level mechanics only. All final creative assets and narrative elements must be original or properly licensed.

## Priorities

1. Prove the castle's spatial architecture and navigation.
2. Build a small third-person traversal prototype.
3. Establish one polished combat encounter.
4. Add one progression loop: exploration → ability/item → newly accessible route.
5. Expand content only after the foundations pass QA.

## Execution tracking

- [Execution board](docs/EXECUTION_BOARD.md)
- [Agent organization](docs/AGENT_ORGANIZATION.md)
- [Initial castle room graph](world/initial-wing.json)
- [Castle graph validator](tests/validate-castle.mjs)

## Documentation

- [Project charter](docs/PROJECT_CHARTER.md)
- [Game design document](docs/GAME_DESIGN_DOCUMENT.md)
- [Castle architecture](docs/CASTLE_ARCHITECTURE.md)
- [Technical architecture](docs/TECHNICAL_ARCHITECTURE.md)
- [Technical architecture review package](docs/TECHNICAL_ARCHITECTURE_REVIEW.md)
- [World data contract](docs/WORLD_DATA_CONTRACT.md)
- [Initial-wing architecture audit](docs/INITIAL_WING_ARCHITECTURE_AUDIT.md)
- [3D architecture diagnostic viewer](prototype/architecture-diagnostic.html)
- [Independent QA acceptance matrix](docs/QA_ACCEPTANCE_MATRIX.md)
- [Production roadmap](docs/ROADMAP.md)

## Engine

Unreal Engine 5 is the provisional target. This is a pre-production decision, not a claim that an engine project or playable build already exists.

## Governance

The project owner / majority CEO has final authority over scope, budget, milestones and acceptance. Leads own their disciplines. QA reports evidence and defects independently. A feature is not complete solely because an agent reports it complete; it requires reproducible validation.

## Current state

Pre-production foundation with an experimental browser gameplay sandbox, architecture diagnostic viewer, validated data contracts and automated design/runtime-logic tests. No Unreal project, packaged production build, final collision validation or accepted vertical slice is claimed.


## Gameplay sandbox and progression data

- [Interactive gameplay sandbox](prototype/playtest.html) — experimental browser simulation, separate from the architectural viewer.
- [Exploration route data](world/initial-wing-exploration.json)
- [Progression graph](world/exploration-progression.json)
- [Gameplay systems architecture](docs/GAMEPLAY_SYSTEMS_ARCHITECTURE.md)
- [Progression state contract](docs/PROGRESSION_STATE_CONTRACT.md)
- [Gameplay systems architecture](docs/GAMEPLAY_SYSTEMS_ARCHITECTURE.md)
- [Progression engine](prototype/systems/progression-engine.mjs)
- [Progression engine tests](tests/progression-engine.test.mjs)
- [Save-state schema](schemas/save-state.schema.json)
- [Save-state validation](tests/validate-save-state.cjs)
- [Browser playtest](tests/playtest-browser.mjs)

The sandbox now consumes the authoritative world/progression JSON and deterministic reference progression engine for region discovery and ability gates. Its simplified geometry and combat values remain test fixtures only. It is not an Unreal build.
