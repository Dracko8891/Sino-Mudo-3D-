# SINO MUDO 3D

**Codename:** Sino Mudo  
**Project type:** Original 3D gothic action RPG with interconnected-castle exploration  
**Status:** Pre-production / Unreal foundation scaffold

## Vision

Create an original third-person 3D action RPG set inside a believable, explorable gothic castle. The castle is a continuous architectural space: rooms, towers, floors, stairs, bridges, courtyards, shafts and secret passages must have coherent physical relationships.

The game combines technical action combat, RPG progression, ability-gated exploration and original gothic lore inspired by public-domain vampire folklore and Central/Eastern European legends.

## Intellectual-property boundary

This is an original project. It does not reuse protected Castlevania characters, names, dialogue, storylines, maps, art, music, UI, enemy designs or other distinctive franchise material. Existing games are references for broad genre-level mechanics only. All final creative assets and narrative elements must be original or properly licensed.

## Priorities

1. Prove the castle's spatial architecture and navigation.
2. Build a small third-person traversal prototype.
3. Establish one polished gameplay encounter.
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
- [Production roadmap](docs/ROADMAP.md)
- [Unreal migration status](docs/UNREAL_MIGRATION.md)
- [SotN structural reference study](docs/REFERENCE_STUDY_SOTN.md)
- [First vertical-slice content plan](docs/VERTICAL_SLICE_CONTENT_PLAN.md)
- [Tools and skills research](docs/TOOLS_AND_SKILLS_RESEARCH.md)
- [External asset register](docs/ASSET_REGISTER.md)

## Engine

The native Unreal project scaffold targets Unreal Engine 5.9 on the isolated branch `production/unreal-engine-foundation`. The project is not yet compiled or validated in Unreal Editor. The existing browser prototype remains a separate diagnostic/reference artifact.

## Governance

The project owner / majority CEO has final authority over scope, budget, milestones and acceptance. Leads own their disciplines. QA reports evidence and defects independently. A feature is not complete solely because an agent reports it complete; it requires reproducible validation.

## Current state

The repository now contains a native Unreal C++ project scaffold with a third-person character, game mode and initial-wing greybox actor. The generated Unreal level, successful engine compilation, playable traversal, production assets and packaged executable are not yet verified. See [Unreal migration status](docs/UNREAL_MIGRATION.md).
