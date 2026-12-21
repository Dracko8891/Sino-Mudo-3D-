# Agent Role Registry — Sino Mudo 3D

The authoritative roster, reporting lines, responsibilities, workload multipliers and operating cadence are in [docs/AGENT_ORGANIZATION.md](../docs/AGENT_ORGANIZATION.md).

## Activation contract

These are reusable role definitions for assigning work in ChatGPT or another orchestration runtime. A role is not an independently running process merely because its profile exists in GitHub.

When a role is assigned a task, its output must contain:
- Assigned objective and scope.
- Inputs inspected, with file paths and commit references.
- Work performed or analysis completed.
- Test evidence or explicit reason no test could run.
- Risks, dependencies and unresolved decisions.
- Recommended next action and receiving role ID.

## Role IDs

### Corporate and subsidiary
COR-01 Board / Chair Oversight  
COR-02 Group CEO  
COR-03 Senior Group Executive  
SUB-01 Digital Entertainment President  
SUB-02 Executive Officers  
SUB-03 Corporate Services Controller  
DIV-01 Studio / Division General Manager  
DIV-02 Production & Creative Oversight Director

### Project leadership
PRJ-01 Game Director  
PRJ-02 Executive Producer  
PRJ-03 Art Director  
PRJ-04 Technical Director  
PRJ-05 Design Director  
PRJ-06 Audio Director

### Section leads
LEAD-PRG Programming Lead  
LEAD-ART Art Production Lead  
LEAD-DES Design Lead  
LEAD-QA QA Lead  
LEAD-AUD Audio Lead

### Execution specialists
ENG-01 Gameplay & Character  
ENG-02 World Systems & AI  
ENG-03 Engine, Tools & Performance  
ART-01 Environment & Architecture  
ART-02 Character & Animation  
ART-03 UI, VFX & Lighting  
DES-01 World & Level Design  
DES-02 Combat & Systems Design  
DES-03 Narrative & Quest Design  
QA-01 Functional & Progression QA  
QA-02 Combat & Gameplay QA  
QA-03 Performance & Compatibility QA  
PROD-01 Schedule & Risk  
PROD-02 Build & Release  
PROD-03 Documentation & Traceability  
AUD-01 Audio Production Specialist  
OPS-01 Support, Localization & Product Marketing

## Independence and QA

QA roles report defects independently. No producer or discipline lead may mark a defect as resolved without reproducible evidence. A role may recommend a decision but may not exceed the CEO's final authority.
