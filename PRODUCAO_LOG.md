# PRODUCAO_LOG.md

## 2026-12-26 — Kaggle + NVIDIA Nemotron integration

### Scope
Implement an isolated, testable NVIDIA Nemotron client and a separate Kaggle
kernel runner without modifying the existing `SINO_MUDO_ENGINEERING_LAB`
notebook or changing Unreal project assets/maps.

### Changes committed to `production/unreal-engine-foundation`
- `tools/kaggle_nemotron/client.py`: dependency-free HTTP client using the
  NVIDIA OpenAI-compatible endpoint; runtime-only `NVIDIA_API_KEY`; bounded
  retries for transient transport/HTTP failures; timeout; strict response
  validation; safe error messages; no API-key logging.
- `tools/kaggle_nemotron/__init__.py`: public package exports.
- `tests/test_nemotron_client.py`: mocked tests for missing credentials,
  successful response, malformed/empty response, HTTP errors, retry, timeout,
  log redaction and strict JSON report parsing.
- `kaggle/sino_mudo_nemotron_lab.py`: separate Kaggle runner; clones the
  public branch into a temporary directory; runs repository Python tests;
  optionally loads Kaggle Secret `NVIDIA_API_KEY`; performs a real short
  connectivity request only when that secret exists; writes a JSON report.
- `kaggle/kernel-metadata.json`: private CPU-only kernel metadata for the
  separate runner; internet enabled for public GitHub checkout.
- `tests/test_kaggle_runner_contract.py`: validates metadata fields,
  matching source file, runner syntax and absence of embedded credentials.
- `kaggle/README.md`: setup, validation, privacy and execution instructions.
- `.github/workflows/validate.yml`: includes `tools/**` and `kaggle/**`
  path filters and validates Python entry-point syntax and Kaggle metadata.
- `PRODUCAO_LOG.md`: this audit trail.

### Preservation
- The existing Kaggle notebook `SINO_MUDO_ENGINEERING_LAB` was inspected at
  the page/metadata level. Its visible state was Draft saved and session
  started. The notebook cell source was not available through the connected
  read-only browser surface.
- The existing notebook was not edited, replaced, or overwritten. Therefore
  no notebook backup was needed or created.
- No Unreal maps, assets, binary files, or Unreal source were modified.
- No Kaggle kernel was pushed, no dataset was published, and no competition
  submission was made.
- No credentials were committed or intentionally printed.

### Validation evidence and boundaries
- GitHub Actions run #194 passed on commit
  `4a6a0ea08acac1e312502881b7df1129d428f5fe`.
- Run #194 passed explicit Kaggle metadata/Python entry-point validation,
  prototype JavaScript syntax, castle graph, Unreal project structure and
  complete Python unittest suite. It reported 25 tests, including 8 Nemotron
  client tests and 3 Kaggle runner contract tests.
- GitHub Actions run #195 also passed on commit
  `40534f7b79626ce1e57699520a634d6ea9ea8249`, with all validation steps
  successful, including Kaggle metadata/Python entry-point validation and
  the complete Python suite.
- Run #195 evidence:
  https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51995593239
- These workflows validate source and contracts only. They do not make a
  live NVIDIA API call or execute the Kaggle kernel.
- Tests were executed by GitHub Actions, not locally by this session.
- The live NVIDIA endpoint has not been called from this session because no
  NVIDIA API credential is available here.
- The Kaggle runner has not been executed or pushed from this session because
  no Kaggle kernel execution/push tool is connected here.
- Unreal Engine 5.9 compilation, Editor map generation and gameplay remain
  local acceptance tasks and are not claimed as completed.

### Security
A Kaggle Jupyter connection URL containing a session token was exposed in the
browser page context. Treat that session token as compromised: restart the
Kaggle notebook session before creating a new external connection. A Kaggle
API token previously shared in chat should be revoked and replaced. Store any
new NVIDIA key only as a Kaggle Secret named `NVIDIA_API_KEY`.

### Current result
The isolated integration code, mocked tests, separate private-kernel source,
metadata, documentation and CI checks are committed. CI is green on the
source commits recorded above. Operational status remains pending until the
Kaggle kernel executes to completion and a real NVIDIA response returns the
expected marker.


## 2026-12-26 — Manual runtime validation workflow

### Added to the PR branch
- `.github/workflows/runtime_validation.yml`: manual-only NVIDIA and Kaggle
  runtime jobs. It does not trigger on push or pull request.
- `tools/kaggle_nemotron/live_check.py`: sends a fixed marker-only request
  to the actual NVIDIA chat-completions endpoint and records HTTP status,
  latency, model, endpoint and marker validity in
  `artifacts/nemotron_live_check.json`. No project source or private assets
  are sent.
- `tests/test_nemotron_live_check.py`: mock tests for valid marker, HTTP
  error status, timeout, missing key and credential redaction.
- `kaggle/README.md`: documents secrets, manual execution, artifact outputs
  and the default-branch dispatch restriction.

### Runtime workflow behavior
- NVIDIA job requires repository Actions secret `NVIDIA_API_KEY`.
- Kaggle job requires `KAGGLE_USERNAME` and `KAGGLE_KEY`, validates
  `kernel-metadata.json`, pushes only the private kernel, polls its status
  until COMPLETE/failure/timeout, and downloads outputs only after COMPLETE.
- Artifacts are retained for 14 days.
- No competition submission, dataset publication, Unreal build or automatic
  execution on pull-request updates is configured.
- The Kaggle kernel's optional model inference requires a separate Kaggle
  Secret named `NVIDIA_API_KEY`; GitHub secrets are not propagated to Kaggle.

### Important dispatch limitation
GitHub only enables `workflow_dispatch` for a workflow file present on the
repository default branch. This new workflow currently exists only on
`production/unreal-engine-foundation`. Therefore it is committed and ready
for review in PR #23, but cannot yet be manually dispatched from the Actions
UI/API while the PR remains Draft and unmerged. Installing a dispatch
bootstrap on `main` would modify the default branch outside this PR and was
not done without explicit authorization.

### Validation and current status
- The NVIDIA live-check script has mock tests; no live HTTP call was made by
  this session.
- The runtime workflow has not been dispatched. GitHub secret values are
  not readable through the connected GitHub integration.
- Kaggle CLI authentication and remote kernel execution have not been
  attempted; no Kaggle secret values were available to this session.
- The new runtime workflow and test file are included in the PR branch.
  Await the normal PR CI run to validate the added mock tests and Python
  contracts. YAML/workflow execution still requires GitHub Actions.
- Unreal Engine 5.9 compilation and Editor validation remain isolated local
  acceptance steps.

### Credential hygiene
A token-shaped string was placed in the user's edited Python code as the
argument to `os.environ.get`, where the environment variable name must
instead be the literal `NVIDIA_API_KEY`. Treat the exposed value as
compromised and revoke/rotate it. Do not copy it into repository secrets,
source code, logs or future prompts. The Python client already uses the
correct environment variable name.


## 2026-12-26 — Runtime workflow consolidation and CI result

### Canonical workflow
- Retained `.github/workflows/live_validation.yml` as the single manual
  runtime workflow. It now uses the tested `live_check.py` script, records
  the requested NVIDIA HTTP status/latency artifact, runs the private Kaggle
  kernel, polls exact terminal states, and retrieves the report only after
  Kaggle reports COMPLETE.
- Runtime reports are uploaded as GitHub Actions artifacts; the workflow no
  longer needs write permission or a bot commit to the PR branch.
- Removed duplicate `runtime_validation.yml` and the push-triggered
  `validate_nemotron_kaggle.yml` so external service checks do not run on
  every branch push. The remaining live workflow is manual-only.
- `kaggle/README.md` now points to the canonical workflow.

### CI evidence
- GitHub Actions run #203 passed on commit
  `4de5251a713f791be37eb842510c0764eb5e6e64`.
- The complete Python suite reported 29 tests passed, including the four
  new live-check mock tests:
  https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51996126595
- This validates only the mocked HTTP behavior and repository source
  contracts. It is not a live NVIDIA call or Kaggle kernel execution.

### Existing external-check run
- Workflow run #1 (`51995871100`) for the former
  `validate_nemotron_kaggle.yml` completed successfully at the Actions job
  level, but its downloaded artifact explicitly reported both NVIDIA and
  Kaggle as `not_configured` and overall `partial`.
- Therefore run #1 did not authenticate to NVIDIA or Kaggle and must not be
  counted as a successful live integration.
- Artifact evidence was inspected from
  `sino-mudo-external-validation-51995871100`.

### Remaining blockers
- The GitHub Actions secrets `NVIDIA_API_KEY`, `KAGGLE_USERNAME`, and
  `KAGGLE_KEY` were absent in run #1. Secret values cannot be read or
  configured through the available GitHub connection. They must be added
  through repository Settings > Secrets and variables > Actions.
- The Kaggle account additionally needs a Kaggle Secret `NVIDIA_API_KEY`
  if Nemotron inference is also to be exercised from inside Kaggle. The
  GitHub secret is not automatically propagated into Kaggle.
- GitHub requires a `workflow_dispatch` workflow to exist on the default
  branch to make it dispatchable. `live_validation.yml` currently exists
  only on the Draft PR branch. No changes were made directly to `main`.
- The live workflow has not been dispatched. No live NVIDIA inference and no
  Kaggle remote kernel run are claimed.
- Unreal Engine 5.9 remains a local build/editor acceptance task.


## 2026-12-26 — PR #23 remote validation workflow

- Updated `tools/kaggle_nemotron/live_check.py` to read the key only through
  `os.environ.get("NVIDIA_API_KEY")`, use endpoint
  `https://integrate.api.nvidia.com/v1/chat/completions` and model
  `nvidia/nemotron-3-ultra-550b-a55b`. The report includes HTTP status,
  latency, returned marker text and marker validation.
- Added `.github/workflows/remote_validation.yml` with manual
  `workflow_dispatch` and a push trigger restricted to validation files on
  `production/unreal-engine-foundation`.
- The workflow reads repository Actions secrets
  `NVIDIA_API_KEY`, `KAGGLE_USERNAME` and `KAGGLE_KEY`; it never prints
  their values. Kaggle CLI output is captured and redacted before reporting.
- NVIDIA report path: `reports/nvidia_live.json`.
- Kaggle report path: `reports/kaggle_remote.json`. It records the remote
  kernel state, poll count, remote test report and sanitized kernel log tail.
- The workflow commits both reports to the branch. Report-only commits are
  excluded from push path filters to prevent recursion.
- No competition submissions, dataset publication, Unreal Engine build or
  private source/asset prompts to NVIDIA are configured.
- Existing `SINO_MUDO_ENGINEERING_LAB` notebook, Unreal maps, assets and
  binaries remain untouched.
- Live status is not claimed until the workflow runs with valid repository
  secrets and the reports confirm a real HTTP 200 marker response plus a
  completed Kaggle kernel.


## 2026-12-26 — First automatic remote-validation execution

- The scoped push trigger launched workflow run
  https://github.com/Dracko8891/Sino-Mudo-3D-/actions/runs/51996821646
  on commit `2c2edc0c3039f2cf7fc55b96e431b034c238dadf`.
- The workflow completed its steps and committed both reports to the PR branch.
  Its final validation correctly failed because the repository secrets were
  absent.
- `reports/nvidia_live.json` reports `missing_secret`; no HTTP request was
  sent. The configured endpoint and model are recorded in the report.
- `reports/kaggle_remote.json` reports `missing_secrets`; Kaggle CLI
  authentication and kernel push were skipped. No remote kernel execution
  occurred.
- Both reports explicitly confirm that no competition submission, dataset
  publication or Unreal build was performed.
- The workflow was corrected so push-triggered runs execute the Kaggle stage;
  the initial run used the manual-input expression on a push event, which
  incorrectly skipped that stage. The corrected run also confirmed that
  Kaggle secrets were absent.
- The PR remains open and Draft. To obtain a successful live run, configure
  the three repository Actions secrets and push a change to one of the
  workflow's watched validation files. Manual dispatch from the Actions UI
  remains unavailable until the workflow exists on the default branch.


## 2026-12-26 — Unreal runtime performance foundation

### Implemented on `production/unreal-engine-foundation`
- Added `USinoMudoPerformanceSubsystem`, an auto-instanced
  `UTickableWorldSubsystem` that samples frame time in two-second windows.
- Added Low, Balanced and High quality tiers using Unreal's supported
  `Scalability::FQualityLevels` / `Scalability::SetQualityLevels` API.
- Added adaptive downshift after two slow windows and conservative upshift
  after eight stable windows. The gap between thresholds provides hysteresis.
- Added tier-specific resolution scaling (65%, 82%, 100%), post-process
  reductions and detail-mode scaling.
- Exposed Blueprint-callable controls to enable/disable auto scaling and
  choose a manual quality tier. Manual selection disables automatic changes.
- Controller skips editor-only and dedicated-server worlds and does not alter
  collision, interaction, progression, save state or gameplay visibility.
- Throttled the player contextual interaction line trace to 10 Hz instead of
  running it every rendered frame.
- Added `docs/PERFORMANCE_ARCHITECTURE.md` with additional asset-side
  optimization requirements, profiling procedure and acceptance criteria.
- Added `tests/test_unreal_performance_contract.py` to the existing Python
  source-contract suite. The repository validation workflow already discovers
  all `tests/test_*.py` files.

### Validation boundaries
- GitHub source-contract tests are expected to validate source presence and
  protected invariants on the next PR CI run.
- No Unreal Engine compilation, Editor launch, GPU benchmark or FPS claim is
  made. The new C++ subsystem must be compiled and profiled locally in UE 5.9.
- Numeric tiers are conservative initial values, not calibrated results.
- Resolution reduction helps GPU-bound scenes; it will not fix CPU-bound
  gameplay, excessive actor ticks, expensive AI, physics or streaming stalls.
- Unreal Engine files remain code/configuration only. No engine build is
  attempted on GitHub Actions.


## 2026-12-26 — Adaptive performance idle-path refinement

- Updated `USinoMudoPerformanceSubsystem::IsTickable()` to return false while automatic scaling is disabled. Manual quality mode no longer wakes the subsystem every world frame just to exit from `Tick()`.
- Updated the interaction-prompt accumulator to retain its fractional 100 ms remainder with `FMath::Fmod`. A long frame hitch no longer permanently shifts the sampling cadence or causes repeated immediate traces while catching up.
- Extended `tests/test_unreal_performance_contract.py` to assert both source contracts and updated `docs/PERFORMANCE_ARCHITECTURE.md`.
- Changes are source-level only. Unreal 5.9 compilation and runtime profiling remain unverified; no FPS gain is claimed.


## 2026-12-26 — Preserve user scalability settings at startup

- Removed the initial call that forced the inferred Low/Balanced/High preset during subsystem initialization. Existing player scalability settings now remain untouched when a game starts.
- The controller applies its project preset only after an actual adaptive tier transition or an explicit manual selection.
- Added a source-contract test to prevent reintroducing a startup override and clarified the behavior in `docs/PERFORMANCE_ARCHITECTURE.md`.
- This change avoids silently downgrading an existing Epic/custom setup at startup. Unreal 5.9 runtime verification is still pending.


## 2026-12-26 — Kaggle runner subprocess resilience

- Added regression tests for subprocess timeout, missing executable and successful execution.
- Confirmed the new tests fail against the previous runner because `run_command` did not exist (Actions run #225, ImportError in `test_kaggle_command_safety`).
- Added `run_command()` to convert `TimeoutExpired` and OS-level launch failures into controlled result statuses instead of aborting the kernel before it can write its JSON report.
- Applied the wrapper to Git checkout, revision lookup and the repository test suite. Failure reports avoid including raw subprocess output or credentials.
- The implementation is awaiting the fresh Actions run for the green verification. Kaggle live execution remains separately dependent on configured secrets.


## 2026-12-26 — Telegram router and isolated Kaggle GPU worker

### Added
- `scripts/router.py`: validates Telegram command payloads, uses the
  NVIDIA Nemotron endpoint with `NVIDIA_API_KEY`, supports `/light`,
  `/gpu` and automatic routing, replies directly for light tasks, and writes
  a bounded `kaggle_job/task_plan.json` for GPU tasks.
- `kaggle_job/kernel-metadata.json`: new private Kaggle script kernel with
  GPU and internet enabled. The existing CPU-only kernel in `kaggle/` is
  preserved.
- `kaggle_job/run.py`: bounded batch worker, strict plan loading, Kaggle
  Secret lookup for `GH_CALLBACK_TOKEN`, and GitHub `repository_dispatch`
  callback. Unknown operations fail rather than being reported as completed.
- `scripts/kaggle_callback.py`: validates job IDs, restricts metrics to
  scalar values, persists a compact result and sends Telegram notification.
- `.github/workflows/kaggle_dispatch.yml`: serializes access to the shared
  task plan and Kaggle kernel, pushes the private worker and monitors its
  terminal state.
- `.github/workflows/kaggle_callback.yml`: handles callback events and
  retries result persistence using fetch/rebase/push rather than swallowing
  push failures.
- `docs/TELEGRAM_KAGGLE_AGENT.md`: records event payload, secrets, setup,
  operational constraints and validation boundary.
- Added router, worker, callback and workflow contract tests. Updated CI to
  install Pydantic and compile the new Python entry points.
- Fixed the earlier runtime-report push race in
  `.github/workflows/remote_validation.yml` with bounded fetch/rebase/push
  retries.

### Important capability boundary
- The current worker implements `json_fingerprint`, a bounded JSON batch
  validation/fingerprinting baseline. It does not yet run the project's
  domain-specific GPU algorithm or load a model. GPU is enabled in Kaggle
  metadata, but no GPU acceleration is claimed until an actual GPU workload
  adapter is implemented and benchmarked.
- A trusted Telegram webhook adapter must submit
  `repository_dispatch` event `telegram-command`. This repository contains
  the receiver/router but not a publicly hosted Telegram webhook service.
- GitHub `repository_dispatch` workflows must exist on the default branch.
  The new workflow definitions currently exist on the Draft PR branch only,
  so live dispatch remains blocked until those workflow files are installed
  on the default branch. No changes to `main` and no merge were made.
- Configure GitHub Actions secrets `NVIDIA_API_KEY`, `TG_BOT_TOKEN`,
  `KAGGLE_USERNAME`, `KAGGLE_KEY`, plus Kaggle Secret
  `GH_CALLBACK_TOKEN`. GitHub secrets are not injected into Kaggle.
- No Kaggle kernel was pushed, no Telegram/NVIDIA live request was made, no
  competition was submitted, and no Unreal asset/map was modified by this
  integration.


### Dispatch isolation refinement
- Replaced the shared `kaggle_job/task_plan.json` with
  `kaggle_job/tasks/<job_id>/task_plan.json`.
- The dispatch workflow now builds a unique runtime package and unique private
  Kaggle kernel ID per task. This avoids plan overwrite and avoids relying on
  GitHub Actions concurrency as a durable queue (GitHub permits only one
  pending run per concurrency group, so bursts can replace a pending run).
- This design permits independent dispatches; Kaggle account GPU quotas may
  still limit simultaneous kernel execution. Failures are surfaced by the
  workflow rather than silently overwriting another task.


## 2026-12-26 — Default-branch Telegram bridge and Vercel webhook

### Added on main
- Added `.github/workflows/telegram_bridge.yml` directly to `main`.
- The default-branch workflow listens for `repository_dispatch: telegram-command`
  and `workflow_dispatch`. It delegates to the reusable
  `.github/workflows/kaggle_dispatch.yml` workflow on
  `production/unreal-engine-foundation`; it does not merge the PR or copy the
  PR implementation into `main`.

### Added on the PR branch
- Added `workflow_call` to `.github/workflows/kaggle_dispatch.yml` with a
  JSON payload input, preserving its existing repository_dispatch trigger.
- Added `api/telegram_webhook.py`, a dependency-free Vercel Python function.
  It validates Telegram's webhook secret header, enforces an explicit chat
  allowlist, limits request/message size, ignores non-text and bot messages,
  and dispatches `telegram-command` to GitHub without logging secrets.
- Added `docs/TELEGRAM_WEBHOOK.md` with Vercel environment variables,
  webhook registration, manual fallback and credential boundaries.
- Added `tests/test_telegram_webhook.py` covering allowed dispatch, rejected
  chat IDs, empty allowlist, non-text updates and oversized messages.

### Required Vercel configuration
- `GITHUB_REPOSITORY=Dracko8891/Sino-Mudo-3D-`
- `GH_DISPATCH_TOKEN`: fine-grained GitHub token with repository Contents
  read/write permission. The Actions-provided `GITHUB_TOKEN` is not available
  inside Vercel.
- `TELEGRAM_WEBHOOK_SECRET`: same secret registered with Telegram.
- `TG_ALLOWED_CHAT_IDS`: explicit comma-separated allowlist; empty means deny.
- Register Telegram's webhook URL as `/api/telegram_webhook`. GitHub Actions
  still requires `NVIDIA_API_KEY`, `TG_BOT_TOKEN`, `KAGGLE_USERNAME` and
  `KAGGLE_KEY`; Kaggle callback still requires its own `GH_CALLBACK_TOKEN`.

### Validation boundary
- GitHub API confirmed the bridge workflow commit on `main` and the webhook,
  tests, documentation and reusable-workflow change on the Draft PR branch.
- No Vercel deployment, Telegram webhook registration, GitHub dispatch,
  NVIDIA live request or Kaggle kernel execution was performed in this
  session. These require configured external secrets and deployment.
- The Kaggle worker still has no project-specific CUDA workload. No fake
  GPU utilization or synthetic VRAM allocation was added. A real domain
  workload must be selected before replacing the JSON baseline.
- PR #23 remains open and Draft; no merge was performed.


## 2026-12-26 — CUDA PBR workload and full Telegram callback route

### Real GPU workload
- Replaced the Kaggle JSON fingerprint placeholder with the explicit
  `generate_pbr_materials` operation in `kaggle_job/run.py`.
- Added `kaggle_job/pbr_generator.py`: PyTorch CUDA procedural generation
  for tileable base-color, roughness, tangent-space normal, height and AO
  maps for basalt_absorptive, slate_conductive and aged_copper.
- The worker requires `torch.cuda.is_available()` and `cuda:0`; no CPU
  fallback or dummy VRAM allocation is permitted.
- Runtime metrics include the actual device name,
  `torch.cuda.memory_allocated()`,
  `torch.cuda.max_memory_allocated()`, generated map count, material count,
  resolution and elapsed time.
- The generated material colors are based on the approved visual bible.
  Roughness, height, normal and AO are procedural starting estimates, not
  scanned or physically calibrated material measurements.
- Added optional in-kernel Nemotron review using Kaggle Secret
  `NVIDIA_API_KEY`, the NVIDIA chat-completions endpoint and
  `nvidia/nemotron-3-ultra-550b-a55b`. Only aggregate runtime metadata is
  sent; texture pixels and private project assets are not uploaded.
- Added tests for operation dispatch, config validation, CUDA-required
  source contract and PBR map contract. These tests do not simulate or claim
  a live GPU run.

### End-to-end dispatch and artifacts
- The PR branch's `.github/workflows/kaggle_dispatch.yml` is now reusable
  through `workflow_call`, copies the PBR generator into each isolated
  Kaggle package, downloads kernel outputs after COMPLETE and uploads the
  output files as a 30-day Actions artifact.
- The callback workflow is also reusable. The default-branch bridge on
  `main` now listens for both `telegram-command` and `kaggle-done`,
  delegating to the corresponding reusable workflows on the PR branch.
- The router only submits GPU tasks when Nemotron returns the implemented
  `generate_pbr_materials` operation. Unsupported GPU requests fail closed.

### Files added/changed in this increment
- Added: `kaggle_job/pbr_generator.py`,
  `tests/test_kaggle_pbr_generator.py`,
  `docs/KAGGLE_PBR_PIPELINE.md`.
- Updated: `kaggle_job/run.py`, `scripts/router.py`,
  `tests/test_kaggle_worker.py`,
  `tests/test_agent_workflow_contract.py`,
  `.github/workflows/kaggle_dispatch.yml`,
  `.github/workflows/kaggle_callback.yml`,
  `.github/workflows/validate.yml`,
  `docs/TELEGRAM_WEBHOOK.md`, `PRODUCAO_LOG.md`.
- On `main`: updated `.github/workflows/telegram_bridge.yml` to route
  Telegram commands, manual commands and Kaggle completion callbacks.
- Earlier in this increment: added `api/telegram_webhook.py`,
  `tests/test_telegram_webhook.py` and Vercel deployment documentation.

### Operational boundaries
- Required Vercel variables: `GITHUB_REPOSITORY`,
  `GH_DISPATCH_TOKEN`, `TELEGRAM_WEBHOOK_SECRET` and
  `TG_ALLOWED_CHAT_IDS`. The allowlist fails closed when empty.
- Required GitHub Actions secrets: `NVIDIA_API_KEY`, `TG_BOT_TOKEN`,
  `KAGGLE_USERNAME` and `KAGGLE_KEY`. Required Kaggle Secrets:
  `GH_CALLBACK_TOKEN` and `NVIDIA_API_KEY`.
- No Vercel deployment, Telegram webhook registration, live NVIDIA request,
  Kaggle GPU kernel run or Unreal import has been performed in this session.
- The GitHub source writes are committed. CI/live validation remains pending.
  PR #23 remains open and Draft; no merge was performed.


## 2026-12-26 — Optional Warden combat source prototype

### Implemented on production/unreal-engine-foundation
- Added `USinoMudoCombatComponent` with validated positive damage, health,
  bounded duplicate attack-instance history, timed invulnerability and
  defeated state.
- Added player light attack (three-step input/damage sequence), heavy attack
  and directional dodge. Dodge currently uses a 0.32-second invulnerability
  window and 1.05-second cooldown; these are provisional tuning values.
- Added `ASinoMudoWarden`, a primitive-mesh optional encounter actor with
  observing, approaching, telegraphing, recovering and defeated states.
- Warden approaches with collision-swept direct movement, telegraphs before
  its committed proximity strike and becomes non-colliding on defeat.
- Updated `Scripts/create_initial_wing.py` to place the Warden inside the
  east Arsenal when generating a new map. Existing maps remain protected by
  the script's refusal-to-overwrite guard.
- Added `tests/test_unreal_combat_contract.py` and documented controls,
  implemented behavior, limitations and local acceptance checks in
  `docs/COMBAT_SLICE_IMPLEMENTATION.md`.
- Updated `docs/VERTICAL_SLICE_SPEC.md`, `docs/EXECUTION_BOARD.md` and
  the Unreal project README to distinguish source implementation from
  tested gameplay.

### Validation boundary
- The new test file is covered by the existing
  `python -m unittest discover -s tests -p "test_*.py" -v` CI step.
- No test execution result for the latest branch head is available yet.
- No UE 5.9 compile, Editor map generation, gameplay session, damage/dodge
  playtest or combat balance test was performed. The Warden's direct movement
  is intentionally documented as a prototype limitation; no NavMesh
  pathfinding, animation, health HUD, audio or VFX is claimed.
- PR #23 remains open and Draft. No merge or local Unreal build was run.


## 2026-12-26 — Acoustic event core and low-cost renderer defaults

- Added event-driven acoustic components and a world subsystem. Emitters publish frequency/strength/radius events; registered listeners receive attenuated stimuli without per-component Tick.
- Added gameplay transmission coefficients for absorptive basalt, conductive slate and aged copper, plus frequency-tolerance resonance detection.
- Integrated the player's unlocked Echo Pulse with the acoustic event route and added a HUD resonance feedback entry point.
- Added low-cost renderer defaults: Lumen GI/reflections and Virtual Shadow Maps disabled, conventional shadow-map budget, volumetric fog disabled, TSR selected, conservative view distance and low scalability groups.
- Connected TSR selection to runtime quality-tier application and added source-contract tests.
- Limits: acoustic coefficients are gameplay abstractions, not measured physical constants. Cull Distance Volumes still require placement in the level. ORM packing is a pipeline requirement (R=AO, G=roughness, B=metallic); existing texture assets have not all been repacked.
- No Unreal 5.9 compile, Editor validation, FPS benchmark or acoustic playtest was performed. PR #23 remains open and Draft.


## 2026-12-26 — Sensory AI and persistent enemy state

- Added a sensory enemy C++ archetype with patrol, investigate, alert, pursue and return states. It receives acoustic events only and requests navigation through AAIController; no sight/perception trace is used.
- Added near/far actor tick intervals based on player distance. Far actors update at a lower cadence; acoustic events still arrive through the event-driven listener.
- Added stable EnemyId persistence to progression and checkpoint saves. Save schema is now version 3; schema-2 saves are rejected and the backup slot is attempted before requiring a new checkpoint.
- Player movement now emits bounded footstep events. Resonant material responses can play an optional configured sound and display the material/frequency in the HUD.
- Patrol points and a valid NavMesh remain level-authoring requirements. The C++ state machine uses AAIController path requests; no Behavior Tree asset or Blackboard has been authored.
- No Unreal compile, navigation test, save migration runtime test or AI playtest was performed.


## 2026-12-26 — Foundry wing progression graph

- Added a structured expansion contract for the Bell Foundry wing: five rooms across three elevations, physical gate transitions, three chained frequency puzzles, two persistent checkpoints, lore collectibles and a return shortcut to the Great Hall.
- Added graph referential-integrity tests for room, gate, puzzle and checkpoint IDs.
- This is deliberately a design/progression graph, not generated Unreal geometry. The room meshes, physical gate placement, NavMesh and map transition still require implementation in the editor/map generator.
- Frequency sequences are fictional gameplay keys, not measured material resonance data.


## 2026-12-26 — Dynamic audio and lightweight resonance feedback

- Added optional per-material resonance sound playback with frequency-adaptive pitch and HUD material/frequency feedback.
- Added an optional looping enemy threat cue whose volume and pitch respond to player proximity and sensory alert/pursuit state, updated only at the enemy's near/far tick cadence.
- Added three low-cost concentric HUD wave rings for Echo Pulse using Canvas line segments; no Niagara, translucent world mesh, flash or post-process is required.
- Corrected the sensory enemy idle patrol path so an enemy with no authored patrol points stops movement rather than requesting a path to world origin.
- Sound assets must be assigned in actor/component defaults and threat loops must be configured to loop. No audio assets, reverb zones, haptic device or runtime mix were fabricated or tested.


## 2026-12-26 — Final source audit and local UE 5.9 checklist

- Bound resonance mechanisms to the acoustic component's native resonance delegate; a matching event from a valid player actor now activates configured mechanisms without requiring a separate E interaction.
- Added a public refresh hook so checkpoint restore reapplies saved defeated-enemy state after player progression has loaded.
- Made checkpoint schema-3 loading backward-compatible with valid schema-2 saves. New saves write schema 3; old v2 saves are accepted with an empty defeated-enemy collection and can be upgraded on the next save.
- Added the local Windows UE 5.9 build/Editor/gameplay/profile guide. No engine build was attempted in hosted runners.
- Confirmed the PBR generator already packs AO/roughness/metallic into ORM RGB and records hashes; its maps remain procedural estimates.
- Source/config review only. No current-head CI run is available yet, no local unittest suite was executed from a full checkout, and no Unreal compile, Editor, NavMesh, sound-device or FPS benchmark was run.
- PR #23 remains open and Draft. No merge was performed.


## 2026-12-26 — CI audit after priority implementation

- Latest repository/static contract workflow passed: Actions run #52003326058 on commit 5c4f8ac73d2ae7600c676eed1ff901d426a15e38.
- The preceding failing source-contract runs were traced to an expansion test assuming every roadmap wing already contained rooms, and stale tests that expected CPU-only Kaggle metadata / an older asset-factory label. The wing test now skips metadata-only stubs, and current contract tests align with GPU-enabled kernel metadata and the current workflow.
- This CI success validates Python/static repository contracts only. It does not compile Unreal C++, launch UE 5.9, instantiate the Foundry map, validate NavMesh, run audio devices or benchmark FPS.
- The latest remote-validation report remains NVIDIA=missing_secret and Kaggle=missing_secrets; no live Nemotron request or Kaggle CUDA kernel run is proven.
- PR #23 remains open and Draft. No merge was performed.


## 2026-12-26 — East Arsenal progression and DataTable source integration

- Extended the Foundry progression graph with East Arsenal: four rooms across three elevations, three puzzle gates, two persistent checkpoints, lore collectibles, a return shortcut and an explicit cross-wing gate from the Bell Foundry.
- Added import-ready Unreal 5.9 CSV sources for eight narrative rows and three material puzzle rows, matching the existing FSinoMudoNarrativeRow and FSinoMudoMaterialPuzzleRow definitions.
- The CSVs are authored design seeds because no confirmed Nemotron Asset Factory run or generated artifact was available at this audit. No AI provenance or physical acoustic measurement is claimed.
- Added contract tests for graph references, CSV schemas, unique row IDs, gameplay bounds and provenance statements.
- DataTable .uasset import/assignment, room geometry, collision, NavMesh, UE 5.9 compilation and runtime traversal remain Editor validation tasks. Existing low-cost renderer settings remain unchanged: Lumen off, Virtual Shadow Maps off, 512 px target textures, ORM packing and adaptive/event-driven tick throttling.
- PR #23 remains open and Draft; no merge performed.


- East Arsenal progression review: aligned each puzzle to the room on the approach side of its gate, so the player can solve the clue before reaching the blocked transition. The graph contract test now enforces this ordering and verifies every gated connection resolves to a physical gate.


## 2026-12-26 — East Arsenal runtime integration

- Added `USinoMudoContentSubsystem`, a no-tick GameInstanceSubsystem that loads configured narrative and material-puzzle DataTables once, validates their row structs, and exposes Blueprint-callable lookups with safe failure when assets are absent.
- Added `Config/DefaultGame.ini` paths for the two imported DataTable assets. CSV sources remain the authoritative import/reimport files; binary .uasset assets are not fabricated.
- Added `ASinoMudoEastArsenalBlockout`, an editor construction-time greybox actor for four connected rooms, collision-enabled floors/walls, portal openings and stair flights. Actor tick is disabled. Level placement and NavMesh configuration remain Editor tasks.
- Added source-contract tests for progression gate ordering, CSV schemas, runtime DataTable wiring, blockout collision/tick policy and preservation of renderer settings.
- CI success on the preceding East Arsenal graph commit does not compile UE C++. New C++ source has not been compiled in Unreal Engine 5.9; editor import, DataTable asset assignment, map placement and traversal remain unverified.
- PR #23 remains open and Draft. No merge performed.


## 2026-12-26 — East Arsenal integration contract correction

- The first CI run after adding the DataTable subsystem and blockout actor found two documentation-string assertions inherited from the CSV-source contract: the README wording no longer contained the exact provenance phrase and the phrase `packed ORM`.
- Restored explicit provenance wording ("not output from a confirmed Nemotron run") and the packed ORM description. No content values or runtime behavior changed.
- Added the explicit SoftObjectPath header include to the subsystem declaration.
- CI run #52007626057 correctly failed on those two stale text assertions after all other 95 tests passed. Revalidation is queued for the corrected commit.
- PR #23 remains open and Draft. No merge performed.


- Follow-up CI #52007711758 passed 96 of 97 tests; the remaining failure was a second exact Markdown emphasis assertion in the existing provenance contract. Updated the README to retain the original emphasized `**not** output` wording. Runtime C++ behavior and CSV data were unchanged.


- Follow-up CI #52007776592 passed 96 of 97 tests; the final remaining failure was the inherited exact phrase `no Lumen` in the README contract. Made the performance statement explicit: no Lumen, no Virtual Shadow Maps. Renderer configuration remains unchanged.


## 2026-12-26 — Silent Vault / Final Bell demo finale

- Opened the East Arsenal north portal by replacing the former solid north wall with two static wall sections and a lintel; the clear opening aligns with the Final Vault south entrance.
- Added `ASinoMudoFinalVaultBlockout`, a construction-time greybox room with static collision geometry and a child-actor final encounter. Static geometry has no Tick.
- Added `ASinoMudoFinalBellEncounter`, an event-driven three-tone acoustic sequence (220, 440 and 660 Hz). It listens to the existing acoustic event component and ignores non-player sources; it has no per-frame Tick.
- Extended the HUD with objective text, timed speaker/dialogue subtitles, DataTable narrative-row lookup and a persistent demo-complete end card.
- Added idempotent demo completion to `ASinoMudoGameMode`.
- Added four final-chamber narrative rows to the existing East Arsenal narrative CSV. Reimport/re-save the CSV DataTable in the Unreal Editor so the GameInstance subsystem can resolve these rows.
- Preserved renderer defaults: Lumen GI/reflections disabled, Virtual Shadow Maps disabled, TSR and 70% screen percentage unchanged. New room geometry uses engine primitive meshes; no new texture maps were fabricated.
- Added final-vault source-contract tests. These validate source/data contracts only; Unreal Header Tool, C++ compilation, Editor placement, DataTable reimport and in-game traversal still require local Unreal Engine 5.9 validation.
- PR #23 remains open and Draft. No merge performed.


- CI run #52011450696 exercised the first final-vault contract commit and found one inherited CSV-count assertion still fixed at eight rows. The narrative contract was updated to expect all twelve rows, and the final-tone constant was moved out of the reflected actor header to keep UHT parsing conservative. The follow-up source-contract run is the validation gate for this correction.


- Added direct player tone selection for the final sequence: keys 1/2/3 select 220/440/660 Hz, and Q emits the selected frequency. This closes the gameplay input path; the previous fixed 440 Hz pulse could not solve a multi-frequency encounter.


## 2026-12-26 — Metroidvania RPG core systems

- Added `USinoMudoFormComponent`: Human/Wolf/Mist/Bat forms, MP consumption and regeneration, capsule/movement/gravity changes, wolf charge against `FragileBarrier` actors, Mist damage absorption while MP remains, and bat sonar.
- Bound form selection to Z/X/C/V, leaving 1/2/3 and Q intact for the acoustic frequency system. Left Ctrl triggers wolf charge; B triggers bat sonar.
- Configured dedicated collision channels `MistPassage` and `FragileBarrier`; Mist ignores the former while the form is active.
- Added `ASinoMudoFamiliarBase` and `USinoMudoFamiliarComponent` for seven original familiar identities, a single active familiar, XP/level progression, 15 Hz familiar simulation, support/revival, rest melody, remote switches, elemental skills, familiar attacks, autonomous sword evolution, Echo Bat swarm volleys and Wraith life drain.
- Added `USinoMudoInventoryComponent`: seven equipment slots, hearts-funded sub-weapons, consumables, relic unlock/activation, weapon damage/multi-hit modifiers, shield/MP mitigation and consumable duplication accessory.
- Integrated Double Jump, Vertical Super Jump, Damage Orb and drain-sword effects into player combat. Seal Key and Identification Scroll act on nearby tagged level actors.
- Expanded HUD with MP bar, active form, active familiar and equipped-item summary. RPG status refresh is throttled to 10 Hz.
- Increased SaveGame schema from 3 to 4. Schema 2/3 checkpoints remain accepted; missing RPG collections receive safe defaults and are persisted on the next checkpoint save.
- Renderer configuration remains low-cost: Lumen GI/reflections disabled, Virtual Shadow Maps disabled, screen percentage 70%; no new texture assets were introduced. Familiar actors use engine primitive meshes, and familiar/component updates are throttled to 15 Hz; the form component runs at 20 Hz.
- CI validates Python/source contracts only. No Unreal Engine build, UHT, Editor session or gameplay benchmark is run on CI runners, as explicitly required.
- PR #23 remains open and Draft; no merge to main.


## 2026-12-26 — Procedural Gothic source meshes and visual integration

- Added deterministic, dependency-free Python generator for five low-poly Gothic OBJ/MTL meshes: pointed portal, grand stair with balustrades, fluted pillar, monumental bell and buttressed crenellated wall.
- Generated OBJ files contain triangulated faces, UV coordinates and explicit normals. MTL files define stone, trim, copper and dark-iron groups. The same files are mirrored under prototype/models.
- East Arsenal and Final Vault expose imported StaticMesh slots and resolve assets under /Game/SinoMudo/Meshes/. Cube geometry remains only as missing-asset fallback; the optional floor slot has no matching source model yet.
- Acoustic bell prefers SM_MonumentalBell. Character accepts an imported USkeletalMesh and AnimInstance class through ACharacter's inherited USkeletalMeshComponent; procedural static proxies hide when the imported skeletal asset is set.
- Final Vault has cool ExponentialHeightFog, soft moonlight and two non-shadowing point lights. Existing Lumen and Virtual Shadow Maps disabled settings were not changed.
- Browser preview loads OBJ and MTL through Three.js OBJLoader/MTLLoader with dark stone and copper palette.
- Added source-contract tests and an architecture-only CC0 catalog. No external character pack is included.
- CI checks Python/source/OBJ contracts only. No Unreal Editor import, UHT/C++ compilation, packaged build or gameplay benchmark was run.
- PR #23 remains open and Draft; no merge to main.


## 2026-12-26 — Campaign zones and data-driven boss phases

### Implemented on production/unreal-engine-foundation
- Added world/campaign-zone-manifest.json with 31 zone contracts, each carrying chapter identity, access requirement, optional flag, map asset path, entry/traversal/mechanism/boss-arena/exit flow nodes, and explicit design_contract_only / not_generated geometry status.
- Added DT_SinoMudo_BossPhases.csv with 62 rows: two phases for every campaign boss from chapters 00–30. Health thresholds and telegraph durations are provisional game-tuning values.
- Added FSinoMudoBossPhaseRow and data-driven loading in ASinoMudoBossBase, including validation of phase order, thresholds, attack IDs, telegraph duration and consistent boss health.
- Added phase/health getters and OnTelegraphCompleted for Blueprint/HUD binding.
- Added DT_SinoMudo_BossPhases.contract.json, tests/test_campaign_boss_level_contracts.py and Scripts/import_boss_phase_datatable.py.
- The Editor importer exports an existing DataTable to Saved/Backups before reimport and refuses a row-struct mismatch.

### Validation boundaries
- The campaign source contains 31 chapters; the new manifest was generated from that source.
- GitHub Actions workflow status must be checked against the final commit. Source-contract CI is not an Unreal C++ build.
- No UE 5.9 compile, DataTable .uasset import, .umap generation, PIE boss encounter or packaged build is claimed.
- All phase thresholds, health values and telegraph times are provisional tuning, not playtest-balanced values.
- Chapter 29 remains optional and is not a prerequisite for the final chapter 30.

### Campaign zone design expansion
- Added a distinct puzzle identity and concept for each of the 31 zones, including vertical profile, traversal challenge, landmark, exploration loop and return route.
- Added boss arena concept/readability/phase-transition briefs; physical dimensions, geometry, collision and runtime encounter behavior remain explicitly pending.
- Added a contract test requiring 31 unique puzzle IDs and a defined boss arena brief for every zone.

### Campaign greybox generation pipeline
- Added Scripts/generate_campaign_greybox.py to generate 31 separate map assets from the zone manifest. It skips existing map assets instead of overwriting them.
- Each map receives five room shells, connected corridors, optional vertical transition steps, a PlayerStart, puzzle marker and boss-arena marker/proxy. If the C++ boss class and imported phase DataTable exist, it also creates a data-configured boss actor.
- Generator records generated/skipped/failed chapter IDs under Saved/CampaignGeneration/campaign_generation_report.json.
- Vertical/inverted profiles are currently visual blockout only; gravity simulation is not implemented. Submerged profiles are room shells only; fluid simulation is not implemented.
- Source and contract tests pass in GitHub Actions. The script has not been run inside UE 5.9, so no .umap assets are claimed as generated.
