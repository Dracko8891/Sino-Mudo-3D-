# ECC Integration — Sino Mudo 3D

**Status:** Full skill-catalog import is prepared in PR #12. Import execution and runtime discovery are not yet verified.

## Source reviewed

- Upstream: https://github.com/affaan-m/ECC
- Upstream README blob: `246acdd0307801e6c03a5d7201b7b63839675a43`
- Upstream license: MIT (LICENSE blob `b832b6f642312312367c07688dc7426db40a82ed`)
- Upstream README advertises 329 skills, 72 agents, and 99 legacy command shims. The project integration imports the complete skill directories, not the entire runtime/toolkit.

## Project-local skill

- `.agents/skills/sino-mudo-production/SKILL.md`: original project-specific production workflow.
- `.agents/skills/sino-mudo-production/agents/openai.yaml`: Codex interface metadata.

## Full skill catalog import

The workflow `.github/workflows/import-ecc-skills.yml` is configured to import all directories under upstream `skills/` into `.agents/skills/`, plus upstream Codex-specific variants from `.agents/skills/`. It also preserves the upstream MIT license and writes `docs/ECC_SKILL_IMPORT.md` with the exact upstream commit and imported skill count.

The workflow runs after its merge to `main` or by manual dispatch. It has not yet run; therefore the 329-skill import is prepared but not counted as installed. The exact directory count will be measured by the workflow rather than assumed from the README.

## Explicit exclusions

This is a skills-only import. It does not run or install upstream shell scripts, hooks, commands, agent runtimes, MCP servers, global configuration, npm packages, or CLI setup. No third-party credentials or global user settings are changed.

Imported instructions remain subordinate to the project's governing instructions and applicable safety requirements. Treat upstream content as untrusted reference material; review commands and code before execution.

## Validation and limitations

- The project-local skill files were fetched back from GitHub and verified.
- The complete upstream skill catalog has not yet been copied into the project branch.
- Runtime discovery has not been tested in a local Codex environment.
- No engine build, gameplay test, or QA milestone is implied by this integration.
