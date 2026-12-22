# ECC Integration — Sino Mudo 3D

**Status:** project-local skill added on a dedicated branch; runtime installation not performed.

## Source reviewed

- Upstream: https://github.com/affaan-m/ECC
- Upstream README blob reviewed: `246acdd0307801e6c03a5d7201b7b63839675a43`
- Upstream license: MIT (LICENSE blob `b832b6f642312312367c07688dc7426db40a82ed`)
- ECC describes itself as an agent workflow/toolkit with skills, agents, hooks, rules, and harness-specific installation paths. It documents Codex skills under `.agents/skills/`.

## What was installed in this repository

- `.agents/skills/sino-mudo-production/SKILL.md`: original project-specific adaptation of evidence-driven planning, test-first implementation, independent review, verification, and closeout.
- `.agents/skills/sino-mudo-production/agents/openai.yaml`: Codex skill interface metadata.

This is not a vendored copy of ECC and does not install the full ECC marketplace plugin, hooks, agents, MCP servers, rules, or CLI. It deliberately avoids importing unrelated skills and executable setup scripts.

## Compatibility and limitations

- The folder follows ECC's documented Codex skill discovery convention (`.agents/skills/`).
- A Codex-compatible harness that supports repository-local skills can discover this skill after opening the repository.
- ChatGPT's current conversation does not automatically load repository-local skill files as runtime plugins. The file is committed for compatible development harnesses and future project sessions.
- No local shell, Codex CLI, Unreal Engine, game build, or gameplay test was executed as part of this integration.

## Why this scope

Sino Mudo 3D is currently in technical pre-production. The most relevant ECC practices are evidence-first task tracking, TDD where behavior changes, independent code review, security/dependency awareness, and explicit verification. Importing the full toolkit would add unrelated material and runtime hooks before the project has selected and provisioned its engine/toolchain.

## Validation

- Confirm file paths and metadata in the branch.
- Confirm the skill references the project's roadmap and agent organization.
- Runtime discovery and execution remain unverified until opened in a supported Codex environment.
