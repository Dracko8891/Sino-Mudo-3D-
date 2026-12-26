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
