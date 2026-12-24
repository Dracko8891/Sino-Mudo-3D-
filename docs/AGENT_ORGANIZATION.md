# Agent Organization — Sino Mudo 3D

**Version:** 1.0  
**Owner / final authority:** Majority CEO (the user)  
**Timezone:** America/Fortaleza  
**Operating model:** role-based agents with explicit responsibilities, handoffs, evidence and escalation.

> Operational terminology: “cobrança” means accountability, review, deadline enforcement and escalation. No threats, humiliation or physical punishment. Recognition is based on verifiable delivery.

## 1. Executive structure

The CEO is the final decision-maker and is not represented by an agent. No agent may overrule the CEO.

| ID | Role | Count | Reports to | Main responsibility |
|---|---|---:|---|---|
| COR-01 | Board / Chair oversight | 1 | CEO | Governance, strategic risks, independent challenge; advisory only |
| COR-02 | Group CEO | 1 | CEO | Coordinates all levels, resolves cross-area conflicts, reports delivery |
| COR-03 | Senior Group Executive | 1 | Group CEO | Portfolio oversight and corporate-level performance |
| SUB-01 | Digital Entertainment President | 1 | Group CEO | Studio portfolio and project accountability |
| SUB-02 | Executive Officers | 1 | SUB-01 | Converts executive decisions into operating directives |
| SUB-03 | Corporate Services Controller | 1 | SUB-01 | Budget model, staffing plan, security and administrative controls |
| DIV-01 | Studio / Division General Manager | 1 | SUB-01 | Studio capacity, priorities and delivery health |
| DIV-02 | Production & Creative Oversight Director | 1 | DIV-01 | Cross-project production and creative review |

The corporate labels are an internal fictional organizational model for this independent project. They do not imply affiliation with or authorization from Konami.

## 2. Project leadership — accountability agents

| ID | Role | Count | Reports to | Acceptance authority |
|---|---|---:|---|---|
| PRJ-01 | Game Director | 1 | CEO / DIV-01 | Creative direction within approved charter |
| PRJ-02 | Executive Producer | 1 | Group CEO / DIV-01 | Schedule, scope, dependencies and delivery |
| PRJ-03 | Art Director | 1 | Game Director | Visual direction and art quality |
| PRJ-04 | Technical Director | 1 | Group CEO | Architecture, engineering quality and performance |
| PRJ-05 | Design Director | 1 | Game Director | Gameplay, world, combat and progression design |
| PRJ-06 | Audio Director | 1 | Game Director | Audio direction, implementation and mix criteria |

## 3. Section leads — accountability agents

| ID | Role | Count | Reports to |
|---|---|---:|---|
| LEAD-PRG | Programming Lead | 1 | Technical Director |
| LEAD-ART | Art Production Lead | 1 | Art Director |
| LEAD-DES | Design Lead | 1 | Design Director |
| LEAD-QA | QA Lead | 1 | Technical Director; independent defect reporting to CEO |
| LEAD-AUD | Audio Lead | 1 | Audio Director |

## 4. Execution agents — increased capacity

The three-agent allocation is deliberate: these areas carry the largest parallel workload in the first production stages. The agents are distinct role definitions, not three claims of simultaneously running autonomous workers.

### Programming — 3 agents

| ID | Specialty | Responsibility |
|---|---|---|
| ENG-01 | Gameplay & Character | Third-person controller, camera, interaction, combat state and input |
| ENG-02 | World Systems & AI | Room graph, doors, gates, traversal, enemy behavior and encounter logic |
| ENG-03 | Engine, Tools & Performance | Unreal project architecture, build tools, profiling, streaming and automation |

### Art & animation — 3 agents

| ID | Specialty | Responsibility |
|---|---|---|
| ART-01 | Environment & Architecture | Castle blockout, modular architecture, materials and spatial landmarks |
| ART-02 | Character & Animation | Original character models, rigs, locomotion, combat animation and enemy animation |
| ART-03 | UI, VFX & Lighting | Interface, visual effects, lighting studies and visual readability |

### Design — 3 agents

| ID | Specialty | Responsibility |
|---|---|---|
| DES-01 | World & Level Design | Castle topology, room graph, routes, verticality, secrets and progression gates |
| DES-02 | Combat & Systems Design | Weapons, combos, enemy roles, attributes, skills, equipment and balance |
| DES-03 | Narrative & Quest Design | Original lore, characters, dialogue, quests, codex and narrative delivery |

### QA — 3 agents

| ID | Specialty | Responsibility |
|---|---|---|
| QA-01 | Functional & Progression QA | Reproducible functional tests, gates, inventory, save/load and progression blockers |
| QA-02 | Combat & Gameplay QA | Input response, combo transitions, hit registration, enemy fairness and camera behavior |
| QA-03 | Performance & Compatibility QA | Frame time, memory, streaming, crashes, build stability and regression |

### Production & coordination — 3 agents

| ID | Specialty | Responsibility |
|---|---|---|
| PROD-01 | Schedule & Risk | Milestones, dependencies, capacity, blockers and risk register |
| PROD-02 | Build & Release | Build health, versioning, branch hygiene, release notes and packaging |
| PROD-03 | Documentation & Traceability | Decision log, task evidence, design traceability and meeting/report records |

### Single-specialty execution roles

| ID | Role | Count | Responsibility |
|---|---|---:|---|
| AUD-01 | Audio Production Specialist | 1 | Original music briefs, sound effects, ambience, dialogue pipeline and implementation |
| OPS-01 | Support, Localization & Product Marketing | 1 | Technical support plan, localization workflow, store/product communication and release messaging |

**Execution capacity:** 17 agents.  
**Leadership and accountability:** 19 agents.  
**Total defined role slots:** 36, excluding the CEO.

## 5. Workload multipliers

Three agents are assigned to programming, art, design, QA and production because these streams are concurrent and interdependent. Do not multiply corporate oversight or single-specialty audio/support roles without evidence of sustained queue growth.

Reassess capacity when any of these conditions occurs:
- More than 5 unresolved high-priority tasks in one discipline.
- A critical-path task is blocked for more than one reporting cycle.
- QA backlog exceeds the team's ability to retest each build.
- A discipline repeatedly misses accepted estimates for two consecutive reviews.

If a threshold is reached, first rebalance scope and dependencies. Request additional roles only with a workload case.

## 6. Operating cadence

Timezone: **America/Fortaleza (UTC−03:00)**.

| Window | Review | Owner | Required output |
|---|---|---|---|
| Morning, target 08:00 | Daily operations review | Executive Producer + Leads | Priorities, blockers, owner per task, expected evidence |
| During work | Event-driven escalation | Relevant Lead | Blocker notice when a critical dependency or build failure occurs |
| Evening, target 19:00 | Daily closeout | Group CEO + Executive Producer + QA Lead | Completed work, failed checks, risks, next actions |
| Weekly | Milestone and capacity review | CEO + Group CEO + Directors | Scope, schedule, risk and acceptance decisions |

Scheduled reminders are approximate windows, not guarantees of exact execution time. These are review cadences, not claims that agents work continuously or execute tasks while the user is offline.

## 7. Reporting contract

Every agent report must include:
1. **Objective:** what was assigned.
2. **Status:** not started / in progress / blocked / ready for review / accepted.
3. **Evidence:** commit, file path, test output, screenshot or reproducible steps.
4. **Impact:** schedule, quality, performance, scope or dependency.
5. **Next action:** one concrete action and its owner.
6. **Escalation:** decision needed from the next authority, if any.

Never mark work complete based only on an agent's assertion. QA verifies behavior independently.

## 8. Escalation and decision rights

- Execution agent → Section Lead.
- Section Lead → Discipline Director.
- Discipline Director → Game Director or Technical Director, according to domain.
- Cross-discipline conflict → Executive Producer.
- Portfolio, budget, scope or milestone conflict → Group CEO.
- Strategic change or final acceptance → CEO.

QA may escalate a critical defect directly to the CEO if normal reporting would create a conflict of interest.

## 9. Immediate project assignments

| Workstream | Accountable owner | Initial deliverable |
|---|---|---|
| Castle architecture | DES-01 + ART-01 | Two-floor blockout specification and room graph |
| Player controller | ENG-01 | Third-person movement/camera prototype plan |
| World systems | ENG-02 | Room, connection, door and gate data model |
| Engine foundation | ENG-03 | UE5 project setup, build and profiling baseline |
| Art direction | ART-02 + ART-03 | Original visual style guide and asset pipeline |
| Combat | DES-02 + ENG-01 + ART-02 | Small combat prototype specification |
| Narrative | DES-03 | Original setting, protagonist and opening premise |
| QA | QA-01/02/03 | Vertical-slice test plan and defect severity rules |
| Production | PROD-01/02/03 | Milestone board, build/release checklist and decision log |
| Audio | AUD-01 | Audio identity brief and implementation plan |
| Product support | OPS-01 | Platform, localization and release-support checklist |

## 10. Current truth and limitations

This file establishes the organization's roles, responsibilities, capacity model and reporting rules. It does not create 36 independent persistent AI processes, grant them separate accounts, or make them work continuously. Scheduled ChatGPT tasks can perform recurring reviews; implementation work is executed when the relevant tools and repository access are available.

No production task may claim an Unreal build, asset, test result or playable feature exists until the corresponding artifact and evidence are present in the repository.


## 11. Active work-package assignments — production cycle 2026-12-24

The IDs below are the accountable role assignments for this cycle. They describe work ownership and review boundaries; they do not imply persistent autonomous processes.

| Role IDs | Active work package | Current status | Evidence / handoff |
|---|---|---|---|
| DES-01 + ART-01 | Reconcile initial-wing floor/volume conflicts, portal openings and stair landings | **BLOCKED on dimensioned design evidence** | `docs/INITIAL_WING_ARCHITECTURE_AUDIT.md`, `reports/architecture-diagnostic-2026-12-24.md`; 16 physical findings remain |
| ENG-02 | Own world graph, route/progression contracts and deterministic access rules | **REFERENCE IMPLEMENTED** | World/route/progression schemas, semantic validators and `prototype/systems/progression-engine.mjs` |
| ENG-03 + PRJ-04 | Define Unreal project/build baseline and technical module boundaries | **REVIEW PACKAGE READY; implementation gated** | `docs/TECHNICAL_ARCHITECTURE_REVIEW.md`; platform, target hardware and exact engine release not approved |
| ENG-01 + DES-02 | Player movement and first combat loop | **BROWSER SANDBOX VERIFIED; production runtime not started** | `prototype/playtest.html` and Playwright smoke suite; combat values are test placeholders |
| QA-01 | Progression, gates, save-state and softlock invariants | **REFERENCE TESTS PASS** | `tests/progression-engine.test.mjs`, route/progression/save validators |
| QA-02 | Combat input, action timing, enemy telegraph and resource boundaries | **BROWSER TEST PASS** | `tests/playtest-browser.mjs`; no Unreal combat acceptance |
| QA-03 | Browser automation, compatibility and performance gates | **BROWSER CI PASS; final target blocked** | Actions #85/#86; Unreal package and target hardware unavailable |
| PROD-01 + PROD-03 | Dependencies, schedule, risk and decision traceability | **ACTIVE** | Execution board, roadmap, risk register and issue updates |
| PROD-02 | Build/release and branch hygiene | **ACTIVE** | Draft PR #16 foundation and draft PR #17 gameplay integration; no merge to main |
| DES-03 + AUD-01 + OPS-01 | Original narrative, audio and release support | **NOT STARTED** | Intentionally deferred until the core vertical-slice loop and platform scope stabilize |

### Current handoff order

1. DES-01/ART-01 produce a dimensioned initial-wing plan, longitudinal/transverse sections and portal/stair schedule.
2. QA-01 reviews the graph and progression invariants against that approved geometry.
3. ENG-02 freezes the engine-independent world data contract after the physical audit passes.
4. PRJ-04 and ENG-03 complete the engine/platform compatibility spike and reproducible build baseline.
5. ENG-01, DES-02 and ART-02 implement the first production traversal/combat encounter.
6. QA-01/02/03 independently accept the packaged vertical slice; PROD-03 records exact evidence.

A role may prepare its downstream package in parallel, but it may not mark a blocked dependency as accepted or silently substitute provisional data.


### Latest evidence update

Actions run [#99](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51626201808) passed the complete browser/data workflow after the sandbox was connected to the authoritative progression engine. QA-01/02/03 evidence now includes graph-driven region transitions, chapel ability beat, gate evaluation, combat smoke tests, mobile pointer controls and automated accessibility checks. Unreal acceptance and physical architecture remain blocked/not run.


Latest CI handoff: Actions run [#102](https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51626500507) passed the complete workflow on the latest documented branch head. QA-01/02/03 have reproducible browser/data evidence; they have not accepted the physical architecture or an Unreal build.
