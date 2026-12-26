# Risk Register — Sino Mudo 3D

**Review date:** 2026-12-25 (19:18 America/Fortaleza)  
**Basis:** repository state at `main` (commit `a499456`) and `research/combat-vertical-slice` (commit `614f61c`); latest verified CI run: [51085909938](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51085909938).  
**Rule:** status reflects repository evidence, not assumed agent activity. Functional role IDs identify accountability only; they do not represent persistent autonomous workers.

| ID | Risk | Severity | Status | Evidence / impact | Owner function | Next control |
|---|---|---|---|---|---|---|
| R-01 | Room clear-height conflicts with upper-floor plates | Critical | Open | Static geometry audit A-01: lower rooms declare 9.5 m clear height while upper galleries sit near +5 m. Physical floor plan cannot be signed off. | DES-01 / ART-01; CEO decision where scope changes | Decide single-height/double-height volumes; reconcile room volumes, floors and wall elevations. |
| R-02 | Engine, version, target platform and minimum hardware remain undecided | Critical | Open | ROADMAP Phase 0 exit items remain unchecked; Issues #2 and #9 are open. No Unreal project/build evidence. | Technical Director / CEO | Approve platform and hardware assumptions, then lock engine/version/template. |
| R-03 | No accepted final-engine playable vertical slice | Critical | Open | A Three.js browser sandbox now exercises traversal and a provisional combat loop, but it is not an Unreal/final-engine build and does not meet the vertical-slice acceptance gate. | ENG-01 / ENG-03 / DES-02 | After the CEO locks the technical baseline, implement and package the minimum player route and encounter in the selected engine. |
| R-04 | Portal geometry lacks explicit dimensions and physical validation | High | Open | Static audit A-04: connection centers exist, but clear width/height, sill and orientation are not authored consistently. | ENG-02 / DES-01 / ART-01 | Define portal schema and populate only from approved design dimensions; validate against wall openings. |
| R-05 | Stair geometry and final-engine traversal are not physically validated | High | Partially mitigated | Browser QA in run [51085909938](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51085909938) passed stair ascent/descent in the experimental blockout. This does not validate human-scale clearances, collision capsule behavior or final-engine traversal. | ENG-01 / DES-01 / QA-01 | Resolve landing/head-clearance geometry and repeat traversal in the selected engine with a documented player capsule and reproducible build. |
| R-06 | GitHub Pages preview remains unpublished | Medium | Open / externally blocked | Issue #10 remains open. The repository setting must enable GitHub Pages with GitHub Actions; no successful deployment URL is evidenced. | PROD-02 / repository owner | Enable Pages with GitHub Actions and rerun the deployment workflow if a public preview is required. |
| R-07 | Browser QA does not establish human playability or final-engine acceptance | High | Partially mitigated | Run [51085909938](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51085909938) passed syntax checks, castle/route/progression validators and Playwright browser assertions for traversal, stairs, touch controls, ability gate, enemy AI/telegraph, damage, dodge, range, resource boundary, light chain, heavy attack and enemy defeat. No human playtest, final-engine build, production animation/hitboxes, performance profile or controller validation is evidenced. | LEAD-QA / QA-01..03 | Preserve the passing CI run; add human playtest and final-engine acceptance only after a reproducible target build exists. |
| R-08 | Visual blockout remains incomplete as architecture | Medium | Open | Towers remain decorative-only; roof/ceiling boundary is undefined (audit A-05/A-06). | ART-01 / DES-01 | Keep areas marked non-navigable; define roof and tower circulation only when the slice needs them. |
| R-09 | Roadmap and execution records are not reconciled with the latest artifacts | Medium | Open | ROADMAP Phase 1 remains unchecked although the room graph and validators exist; browser exploration/combat evidence is recorded in PR #13 and QA documentation, not reflected as a completed roadmap phase. | PROD-03 | Reconcile documentation with evidence while keeping physical sign-off, engine implementation and final acceptance unchecked. |

## Executive escalation to CEO

1. **Architecture decision:** approve the intended vertical-volume classification for west library, east arsenal and entrance/chapel. Do not resolve by silently changing dimensions.
2. **Technical baseline:** decide target platform/minimum hardware and engine/version. Until then, engine-specific implementation and build acceptance remain blocked.
3. **Scope sequencing:** prioritize one physically coherent, traversable route and a minimal final-engine player before expanding art, narrative, audio or RPG systems.
4. **Publishing decision:** enable GitHub Pages only if a public browser preview is required; this is an external repository setting, not a code defect.

## QA gate

Latest verified run: [GitHub Actions 51085909938](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51085909938), commit `614f61c` on `research/combat-vertical-slice`, completed successfully on 2026-12-22. Its job log ends with:

> PLAYTEST PASS: traversal, stair ascent/descent, touch controls, ability gate, enemy telegraph and autonomous AI, damage, dodge, range rejection, resource boundary, light chain, heavy attack and enemy defeat.

The same run passed JavaScript syntax checks and the castle, exploration-route and progression validators. This is automated QA of the experimental Three.js browser blockout only. It is not a final-engine build, human playtest, performance certification or vertical-slice acceptance.

## Closure policy

A risk may be closed only with a linked decision, code change, successful test/build, or other reproducible evidence that directly addresses it. Documentation of a plan alone does not close implementation risk.


## Review delta — 2026-12-23 (19:29 America/Fortaleza)

- Compared with the previous recorded baseline at c93adaf, two commits were added to main: 6481c6b (docs: record Dec 23 operational review delta) and a499456 (docs: correct Dec 23 operational review snapshot). Both modify only docs/RISK_REGISTER.md; the first records the review delta and the second corrects its timestamp/baseline and snapshot wording. No game code, world data, prototype, build configuration or test files changed.
- Current branch heads: main at a499456, research/sotn-structure-to-3d at e3659da, and research/combat-vertical-slice at 614f61c. PR #11 and PR #13 remain open and draft. PR #13's QA section still says the final browser result is pending, contradicting successful Actions run [51085909938](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51085909938); update the PR description before requesting review.
- The latest 30 Actions runs contain no run newer than [51085909938](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51085909938). Run 51085909938 completed successfully on 2026-12-22 against 614f61c; its validate job passed syntax checks, castle/route/progression validators and the Playwright browser playtest. The job steps are individually marked successful. This remains experimental browser QA only.
- The repository reports 12 open issues. The critical architecture and technical-baseline decisions, final-engine implementation, GitHub Pages configuration and human playtest remain unresolved.
- No risk is closed by this review. R-05 and R-07 remain partially mitigated by experimental browser QA only. No implementation or new QA evidence was added to the repository after the prior review; the two new commits are documentation-only.


## Review delta — 2026-12-24 (19:40 America/Fortaleza)

- Rechecked the repository, current branch heads, open pull requests, workflow runs, and the current `docs/AGENT_ORGANIZATION.md` / `docs/ROADMAP.md` in the production work branches. The default branch `main` remains at `b73d06a`; no production branch has been merged into `main`.
- New production work is present on two separate draft PRs:
  - PR #16, `production/initial-wing-foundation`, head `c790a73`: adds the initial-wing architecture audit, technical baseline proposal, technical architecture review, world-data contract, world graph JSON Schema, physical-geometry diagnostic, read-only 3D diagnostic viewer, QA acceptance matrix, updated execution board/roadmap/risk register, and CI validation. The diagnostic reports 16 unresolved physical findings: 4 vertical overlaps, 9 portals missing clear width/height, and 3 missing stair landing/head-clearance values. It is report-only and intentionally does not make CI fail.
  - PR #17, `production/gameplay-systems-foundation`, head `4634589`, based on PR #16: integrates the experimental browser playtest, route/progression source data, JSON Schemas, semantic validators, deterministic progression reference engine, versioned save-state schema/fixture/restore validation, graph-driven region transitions, and expanded Playwright coverage. It remains an experimental browser/reference implementation, not an Unreal runtime or packaged build.
- PR #16 changes 15 files; PR #17 changes 23 files. Both remain open and draft. Existing research PRs #11 and #13 remain open; no merge or final acceptance is recorded.
- Latest verified full CI on the current PR #17 head is Actions run [51626728255](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51626728255), commit `4634589`, completed successfully on 2026-12-24. The `validate` job passed JavaScript syntax checks, world/route/progression/save-state schema validation, semantic references, castle graph/reachability, route and progression validators, deterministic progression tests, physical diagnostic execution, and the complete Playwright browser playtest. The log ends with `PLAYTEST PASS` for traversal, stair ascent/descent, touch controls, ability gate, enemy telegraph/AI, damage, dodge, range, resource boundary, light chain, heavy attack and enemy defeat.
- Several earlier CI runs on the new production branch failed during iterative fixes (including input/touch and progression-floor behavior); subsequent runs passed, with the latest head green. Do not hide the intermediate failures; the current head has a successful regression run.
- The latest CI success does not resolve the 16 physical architecture findings. No architecture sign-off, human playtest, Unreal project/build, packaged target, final-engine QA, or performance certification is evidenced. Engine/platform/hardware decisions remain unapproved.
- Risk disposition: R-01 and R-04 remain OPEN with quantified diagnostics; R-02 remains OPEN pending CEO technical baseline decision; R-03 remains OPEN because no final-engine slice exists; R-05 and R-07 are only PARTIALLY MITIGATED by browser automation; R-06 remains externally blocked pending Pages settings; R-08 remains OPEN; R-09 is partially mitigated by the updated roadmap/board on PR #16/#17 but remains open until those changes are reviewed and integrated.
- Governance clarification: `docs/AGENT_ORGANIZATION.md` still defines 36 role slots as accountability assignments, not 36 concurrently running autonomous workers. The production branch adds explicit evidence-based work packages and QA handoffs; these documents do not prove independent agent execution.
- No risk is closed by this review. PR #16 and #17 are not merged. No Unreal build or production vertical slice is claimed.

## Review delta — 2026-12-25 (19:18 America/Fortaleza)

### Risk disposition update

| ID | Severity | Updated status | Current evidence and required control |
|---|---|---|---|
| R-01 | Critical | Open | Physical room-height/floor conflicts remain unresolved; no approved architectural decision. |
| R-02 | Critical | Open, narrowed | PR #23 selects Unreal Engine 5.9 and a C++ project template. Target platform and minimum hardware remain unapproved; CEO decision still required. |
| R-03 | Critical | Open, partially reduced | Native UE 5.9 project scaffold, character, game mode and greybox source exist on PR #23. No Unreal Editor compile, generated map, packaged build or accepted vertical slice is evidenced. |
| R-04 | High | Open | Portal dimensions and physical validation remain outstanding. |
| R-05 | High | Partially mitigated | UE greybox source defines 29 provisional stair risers and automated source contracts. No in-editor collision/capsule traversal has been recorded. |
| R-06 | Medium | Open / external | No successful Pages deployment evidence found in this review. |
| R-07 | High | Partially mitigated | Browser CI for combat phases, Warden AI, local save/load, defeat/retry accessibility and dynamic objectives passed on tested commits. UE source-contract CI passed, but no engine runtime or human QA. |
| R-08 | Medium | Open | Visual identity tokens and animation manifests exist; final character model, rig, production animation and complete environment assets are not evidenced. |
| R-09 | Medium | Open | Main ROADMAP remains stale; updated UE 5.9 roadmap is on PR #23, not integrated. |
| R-10 | High | Open | Main has commit 1b6823f adding only SinoMudoCheckpoint.cpp; its header and .uproject are on PR #23, not main. No push workflow run was found for the main commit. |
| R-11 | High | Open | PR #23 is draft and GitHub reports mergeable=false. Its latest head 0960764 postdates the latest successful CI run 51824591984; no workflow run was found for the current head. |

### Verified repository delta

- Main advanced from 401a971 to 1b6823f. Commit 1b6823f adds Unreal/SinoMudoUE5/Source/SinoMudo/Game/SinoMudoCheckpoint.cpp (67 lines). No push-triggered Actions run was found for this commit.
- PRs #18–#22 add browser-reference systems: deterministic combat action phases; Warden AI and terminal defeat; validated browser session persistence; accessible defeat/retry; and progression-driven objective guidance. All five recorded Actions runs passed: 51700267694, 51701561127, 51702016906, 51702346057 and 51702900775.
- PR #23 adds an isolated UE 5.9 C++ project scaffold, third-person character, game mode, initial-wing greybox actor, 29 provisional stair risers, editor Python map-generation script, source/project validators, checkpoint/save subsystem, interaction/gate/progression source, checkpoint feedback HUD, procedural interaction gesture and machine-readable art/animation manifests.
- PR #23 changed-file inventory: .github/workflows/validate.yml; .gitignore; README.md; Unreal/SinoMudoUE5 project descriptor, Config, QA, Scripts, Targets and Source files; art/character/afinador/animation_manifest.json; art/visual_tokens.json; docs/ASSET_REGISTER.md, CHARACTER_ANIMATION_SPEC.md, EXECUTION_BOARD.md, GAME_DESIGN_DOCUMENT.md, INITIAL_WING_GEOMETRY_AUDIT.md, REFERENCE_STUDY_SOTN.md, ROADMAP.md, TECHNICAL_ARCHITECTURE.md, TOOLS_AND_SKILLS_RESEARCH.md, UNREAL_MIGRATION.md, VERTICAL_SLICE_CONTENT_PLAN.md and VISUAL_IDENTITY_BIBLE.md; tests/test_unreal_blockout.py; world/initial-wing-progression.json.
- PR #23 remains draft, base main at 401a971, head production/unreal-engine-foundation at 0960764, and GitHub currently reports mergeable=false.
- Actions run 51824591984 passed source-level checks for JavaScript syntax, castle graph, Unreal project structure and Python source contracts. It did not compile Unreal C++, create or open a map, execute gameplay, or package a build. The run predates the current branch head 0960764; no run was found for that head.
- Main/docs/ROADMAP.md still shows engine selection and all implementation phases unchecked. PR #23 branch roadmap selects UE 5.9 and marks source scaffolding implemented, while keeping platform/hardware approval, Editor compile, map generation, traversal and final acceptance unchecked.
- docs/AGENT_ORGANIZATION.md continues to define 36 role slots as accountability definitions, not evidence of 36 concurrently executing autonomous agents.

### CEO escalation and next controls

1. Approve target platform and minimum hardware; UE 5.9 is the selected branch baseline, not proof of runtime compatibility on a target machine.
2. Resolve PR #23 mergeability and reconcile main's isolated checkpoint source with the complete Unreal scaffold.
3. Rerun CI on the latest PR #23 head after all current commits.
4. Obtain a real UE 5.9 Editor compile, generate/save/reopen the initial map, and record traversal of entrance, stair, landing and upper gallery.
5. Resolve the outstanding architectural geometry and portal dimensions before declaring the wing accepted.
6. Reconcile main ROADMAP and risk register after the production PR stack is reviewed and integrated.

No risk is closed by this review. No Unreal build, generated map, packaged executable, human playtest or final vertical-slice acceptance is claimed.


## Review delta — 2026-12-26 (19:15 America/Fortaleza)

### Repository comparison

Compared with the prior reviewed main commit `55ee91b`, `main` is ahead by seven commits and has no divergence behind that baseline:

- `774f037` — adds the default-branch dispatcher for remote validation.
- `3ad50e0` — adds the Telegram workflow bridge.
- `e7d813a` — routes Kaggle completion callbacks from the default branch.
- `a5e825f` — adds the Asset Factory manual-dispatch entrypoint.
- `38f2ec4` — adds the Nemotron main-branch workflow dispatcher.
- `e33c3fb` — adds the Nemotron manual workflow-dispatch entrypoint.
- `948d42e` — grants the reusable workflow scoped `contents: write`.

Files added on main:
- `.github/workflows/assets_factory.yml`
- `.github/workflows/live_validation.yml`
- `.github/workflows/nemotron_coder_dispatch.yml`
- `.github/workflows/nemotron_dispatch.yml`
- `.github/workflows/telegram_bridge.yml`

These are workflow/orchestration changes. No game code, Unreal map, asset, or engine build was added to main in this seven-commit delta.

### Production branch delta

The current `production/unreal-engine-foundation` head is `f332e97`. It is 309 commits ahead of the previously reviewed PR head `0960764`; PR #23 remains open, Draft, and GitHub currently reports `mergeable=false`.

New source-level systems in the PR include:
- Acoustic bell, acoustic component/subsystem, and sensory enemy.
- Combat component and Warden behavior.
- East Arsenal blockout, Final Vault blockout, Final Bell encounter, resonance markers and mechanisms.
- Inventory, content, familiar and form components.
- Adaptive performance/scalability subsystem and interaction-trace throttling.
- Character, HUD, checkpoint and save-system refinements.
- East Arsenal narrative/material-puzzle DataTables and visual/animation manifests.
- Build, local QA, performance, Kaggle/NVIDIA, Telegram and production documentation/workflows.

Representative recent commits include `1336751`, `bd34d97`, `06db3fc`, `d86ecca`, `eb6652b`, `350346d`, `5ed9ece`, `0180136`, `ce20ed6`, `0231fa0`, `a022825`, `6a55bfc`, and `948d42e`. This is source and workflow implementation in the PR branch, not proof of an Unreal runtime build or a playable packaged game.

### QA evidence

- Current PR head `f332e97`: GitHub Actions run [52016299740](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/52016299740) completed SUCCESS on 2026-12-26. The job passed Python router/Kaggle metadata validation, prototype JavaScript syntax, castle graph, Unreal project structure, and Unreal source-contract checks.
- The run does not compile Unreal, launch the Editor, generate/save/reopen a level, run in-engine traversal, package a build, or profile target hardware.
- Five source-validation runs immediately before the latest head included failures at commits `3573539`, `04efae5`, and `ae726c6`; later commits corrected the issues and the current head is green.
- Python/Nemotron mock suite evidence: Actions run [51996126595](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51996126595), reported 29 tests passing. This validates mocked client/report behavior, not a live NVIDIA request.
- The committed remote reports currently say `NVIDIA=missing_secret` and `Kaggle=missing_secrets`. The external Kaggle job did not start; no authenticated NVIDIA request was made. No Kaggle kernel completion or remote artifact is evidenced.
- The PR documentation records that no Unreal build is performed by these workflows. Unreal Editor compilation, map generation, collision/traversal and packaging remain local acceptance tasks.

### Updated risk disposition

| ID | Severity | Status at 2026-12-26 | Evidence and required control |
|---|---|---|---|
| R-01 | Critical | Open | Physical room-height/floor and portal dimensions still require approved geometry and Editor validation. |
| R-02 | High | Partially reduced | UE 5.9/C++ template is selected in PR #23; target platform and minimum hardware remain unchecked in the main roadmap and require CEO approval. |
| R-03 | Critical | Open | Source foundation is much broader, but there is still no proven Unreal Editor compile, generated map, packaged build or accepted vertical slice. |
| R-04 | High | Open | Portal dimensions and clearances have not been physically validated. |
| R-05 | High | Partially mitigated | Source-contract CI is green; no Editor collision, player-capsule stair traversal or human traversal evidence exists. |
| R-06 | Medium | Open / conditional | No successful GitHub Pages deployment URL was verified. Keep open if a public preview remains a requirement. |
| R-07 | High | Partially mitigated | Browser and source-contract automation exist; no human playtest or in-engine QA evidence exists. |
| R-08 | Medium | Open | Visual tokens and animation manifests exist, but final models, rigs, animations, lighting and audio acceptance are not evidenced. |
| R-09 | High | Open | Main `docs/ROADMAP.md` remains behind the production branch roadmap and still has UE 5.9 selection unchecked. Reconcile only after PR review; do not mark engine build gates complete. |
| R-10 | High | Open | PR #23 remains Draft and GitHub reports `mergeable=false`; its branch has 309 commits since the previous reviewed head. Review the diff and reconcile before merge. |
| R-11 | High | Open / externally blocked | NVIDIA and Kaggle reports show missing secrets. Configure repository Actions secrets through GitHub settings; never place values in source, logs or chat. |
| R-12 | Medium | Open | New orchestration dispatchers exist on main, but no successful live NVIDIA inference or completed Kaggle kernel is evidenced. Treat workflow availability and external execution as separate states. |
| R-13 | High | Open | Adaptive performance controller is source-implemented only. Thresholds are policy values, not measured performance. Require UE build and hardware profiling before claiming FPS or memory improvements. |

### CEO escalations

1. Approve target platform and minimum hardware; UE 5.9 is selected in the PR roadmap but platform scope is still open.
2. Decide whether to configure the required NVIDIA and Kaggle Actions secrets and run the external validation workflows. The latest reports explicitly show both services unconfigured.
3. Keep PR #23 Draft while reviewing the 309-commit delta and resolving `mergeable=false`; do not equate source-contract CI with engine acceptance.
4. Prioritize UE 5.9 Editor compile, map generation/save/reopen, player traversal and packaged build evidence before expanding further systems.
5. Require measured profiling before accepting the adaptive scalability subsystem as a performance improvement.

No risk is closed by this review. No Unreal build, Editor session, live NVIDIA inference or completed Kaggle kernel is claimed.
