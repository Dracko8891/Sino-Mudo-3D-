# Risk Register — Sino Mudo 3D

**Review date:** 2026-12-21  
**Basis:** repository state at `main`, latest commit `52fcc4d`.  
**Rule:** status reflects repository evidence, not assumed agent activity. Functional role IDs identify accountability only; they do not represent persistent autonomous workers.

| ID | Risk | Severity | Status | Evidence / impact | Owner function | Next control |
|---|---|---|---|---|---|---|
| R-01 | Room clear-height conflicts with upper-floor plates | Critical | Open | Static audit A-01: lower rooms declare 9.5 m clear height while upper galleries sit near +5 m. Physical floor plan cannot be signed off. | DES-01 / ART-01; CEO decision where scope changes | Decide single-height/double-height volumes; reconcile room volumes, floors and wall elevations. |
| R-02 | Engine, version, target platform and minimum hardware remain undecided | Critical | Open | ROADMAP Phase 0 exit items unchecked; Issue #2 and #9 open. No Unreal project/build evidence. | Technical Director / CEO | Approve platform and hardware assumptions, then lock engine/version/template. |
| R-03 | No playable vertical slice | Critical | Open | Spec exists, but no player controller, combat implementation, enemy build or reproducible gameplay build evidenced. | ENG-01 / ENG-03 / DES-02 | Implement minimum player traversal slice in selected engine. |
| R-04 | Portal geometry lacks explicit dimensions and physical validation | High | Open | Static audit A-04: connection centers exist, but clear width/height, sill and orientation are not authored consistently. | ENG-02 / DES-01 / ART-01 | Define portal schema and populate only from approved design dimensions; validate against wall openings. |
| R-05 | Stair traversal and landings are unvalidated | High | Open | 29 risers and provisional 5 m rise exist in source; no collision capsule, landing/head-clearance validation or traversal evidence. | ENG-01 / DES-01 / QA-01 | Add landing/clearance geometry and run ascending/descending traversal tests in build. |
| R-06 | GitHub Pages preview remains unpublished | Medium | Open / externally blocked | Issue #10: previous deployment reached configure-pages after syntax/graph checks, then failed because Pages was not configured. No successful deployment URL. | PROD-02 / repository owner | Enable Pages with GitHub Actions and rerun manual deployment. |
| R-07 | No browser runtime or gameplay QA evidence | High | Open | QA matrix is authored but explicitly test-design only; browser runtime and collision/combat tests not run. | LEAD-QA / QA-01..03 | Obtain runnable build, execute matrix and attach captures/logs with build identifier. |
| R-08 | Visual blockout remains incomplete as architecture | Medium | Open | Towers decorative-only; roof/ceiling boundary undefined (audit A-05/A-06). | ART-01 / DES-01 | Keep areas marked non-navigable; define roof and tower circulation only when slice needs them. |
| R-09 | Roadmap checkboxes do not reflect all artifacts already committed | Medium | Open | ROADMAP Phase 1 still leaves room/connection data unchecked despite `world/initial-wing.json` and validator existing; board has newer evidence. | PROD-03 | Reconcile roadmap checkboxes with acceptance gates, without marking physical/gameplay work complete. |

## Executive escalation to CEO

1. **Architecture decision:** approve the intended vertical-volume classification for west library, east arsenal and entrance/chapel. Do not resolve by silently changing dimensions.
2. **Technical baseline:** decide target platform/minimum hardware and engine/version. Until then, engine-specific implementation and build acceptance remain blocked.
3. **Scope sequencing:** prioritize one traversable room-to-room route with a working player before expanding art, narrative, audio or RPG systems.
4. **Release access:** enable GitHub Pages if a public browser preview is required; this is a repository setting, not a code defect.

## QA gate

The following are the only currently documented automated checks with prior passing evidence: prototype JavaScript syntax and castle graph validation (9 rooms, 9 connections, 9 reachable rooms) in workflow run [50845203263](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/50845203263). That workflow later failed at Pages configuration. No new workflow run is associated with the latest commit. No browser, collision, combat, performance or playable-build QA is claimed.

## Closure policy

A risk may be closed only with a linked decision, code change, successful test/build, or other reproducible evidence that directly addresses it. Documentation of a plan alone does not close implementation risk.
