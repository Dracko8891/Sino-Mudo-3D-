# Risk Register — Sino Mudo 3D

**Review date:** 2026-12-23 (19:29 America/Fortaleza)  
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

## Production cycle opening — 2026-12-24

- Opened `production/initial-wing-foundation` for the initial production cycle.
- Added `docs/INITIAL_WING_ARCHITECTURE_AUDIT.md`. The audit identifies overlap between the +5 m upper floor and declared 9.5 m lower clear-height volumes where galleries occupy the same footprint. The great hall is explicitly double-height; library, arsenal, entrance and chapel classifications require measured sections and/or CEO decision. No dimensions were silently changed.
- Added `docs/TECHNICAL_BASELINE_PROPOSAL.md`. Unreal Engine 5 remains provisional; Windows PC is a proposal only. Platform, minimum hardware, exact engine version and project template remain unapproved.
- Added `docs/QA_ACCEPTANCE_MATRIX.md`. Unreal traversal/performance tests remain NOT RUN/BLOCKED until a reproducible target build and hardware baseline exist.
- Reconciled `docs/ROADMAP.md` and `docs/EXECUTION_BOARD.md` with the distinction between browser experiments and final-engine production.
- No Unreal project, packaged build, physical architecture sign-off or final vertical-slice acceptance was created by this documentation cycle.
- Functional role IDs remain accountability assignments, not persistent autonomous workers.

### Current escalations
1. CEO: decide spatial treatment for library, arsenal and chapel after DES-01/ART-01 provide measured alternatives.
2. CEO: approve first platform and minimum hardware after PRJ-04 recommendation.
3. CEO: approve exact Unreal version and project template after ENG-03 compatibility review.

This review adds production specifications and traceability only. It does not close R-01, R-02, R-03, R-04, R-05 or R-07.


## Diagnostic evidence update — 2026-12-24

- Added an engine-independent schema, a physical geometry diagnostic and a PR validation workflow.
- Actions run [51617242767](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51617242767) completed successfully. It checked script syntax, schema JSON syntax, the existing graph validator and the new diagnostic.
- The diagnostic reported 16 blockers: four unresolved vertical overlaps, nine portal dimension omissions and three missing stair landing/head-clearance values. Detailed report: `reports/architecture-diagnostic-2026-12-24.md`.
- R-01 remains OPEN. The diagnostic makes the four overlapping room/floor relationships explicit but does not choose their intended design.
- R-04 remains OPEN. All nine portal records still lack clear width and height.
- R-05 remains OPEN / partially mitigated. The stair's rise arithmetic is consistent, but landing and head-clearance measurements remain absent.
- The workflow's diagnostic step is report-only. A successful workflow means the checks executed, not that the geometry passed. No architectural risk was closed by this CI run.


## Schema-validation closure update — 2026-12-24

- The schema is now compiled and applied to `world/initial-wing.json` by Ajv 8.17.1 in strict mode.
- Runs #61, #62 and #63 exposed schema defects before the corrected contract passed. The union type was rewritten with `anyOf`, and the ID pattern was expanded to accept the existing uppercase level IDs `L0` and `L1`.
- Actions run [#64](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51617709180) passed all workflow steps, including actual graph-vs-schema validation.
- This closes the schema/tooling defect only. R-01, R-04 and R-05 remain open because the geometry and physical dimensions are not resolved.


## Diagnostic viewer update — 2026-12-24

- Added `prototype/architecture-diagnostic.html` as a read-only visual diagnostic based on the source graph.
- Actions run [#69](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51618189068) passed its module syntax check plus schema, graph and diagnostic checks.
- The viewer improves inspection but does not close R-01, R-04 or R-05. It is not a surveyed drawing, final-engine scene or runtime acceptance.
