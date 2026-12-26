# PRODUCAO_LOG.md

## 2026-12-26 — Kaggle + NVIDIA Nemotron integration

### Scope
Implement an isolated, testable NVIDIA Nemotron client and a separate Kaggle
kernel runner without modifying the existing `SINO_MUDO_ENGINEERING_LAB`
notebook or changing the Unreal project assets/maps.

### Changes committed to `production/unreal-engine-foundation`
- `tools/kaggle_nemotron/client.py`: dependency-free HTTP client using the
  NVIDIA OpenAI-compatible endpoint; runtime-only `NVIDIA_API_KEY`; bounded
  retries for transient transport/HTTP failures; timeout; strict response
  validation; safe error messages; no API-key logging.
- `tools/kaggle_nemotron/__init__.py`: public package exports.
- `tests/test_nemotron_client.py`: mocked tests for missing credentials,
  success, malformed/empty response, non-retryable HTTP, transient retry,
  timeout, log redaction and strict JSON report parsing.
- `kaggle/sino_mudo_nemotron_lab.py`: separate Kaggle runner; clones the
  public branch into a temporary directory; runs repository Python tests;
  optionally loads Kaggle Secret `NVIDIA_API_KEY`; performs a real short
  connectivity request only when that secret exists; writes a JSON report.
- `kaggle/kernel-metadata.json`: private kernel metadata for the separate
  runner, with GPU disabled and internet enabled for public GitHub checkout.
- `kaggle/README.md`: setup, validation, privacy and execution instructions.

### Preservation
- The existing Kaggle notebook `SINO_MUDO_ENGINEERING_LAB` was inspected at
  the page/metadata level. Its visible state was Draft saved and session
  started. The notebook cell source was not available through the connected
  read-only browser surface.
- The existing notebook was not edited, replaced, or overwritten. Therefore
  no notebook backup was needed or created.
- No Unreal maps, assets, binary files, or project source were modified.
- No Kaggle kernel was pushed, no dataset was published, and no competition
  submission was made.
- No credentials were committed or intentionally printed.

### Validation evidence
- The kernel metadata JSON was constructed as valid JSON with a matching
  Python `code_file` in the same Kaggle source directory.
- Unit tests were added to the existing `tests/` suite and should be run by
  GitHub Actions. Do not describe them as locally executed by this session.
- A previous GitHub Actions run #185 completed its source validation steps
  before the integration commits; that run does not validate these new files.
- Await a new Actions run on the updated branch before claiming CI success.
- The live NVIDIA endpoint has not been called from this session because no
  NVIDIA API credential is available here.
- The Kaggle runner has not been executed or pushed from this session because
  no Kaggle kernel execution/push tool is connected here.
- Unreal Engine 5.9 compilation, Editor map generation, and gameplay remain
  local acceptance tasks and are not claimed as completed.

### Security
A Kaggle Jupyter connection URL containing a session token was exposed in the
browser page context. Treat that session token as compromised: restart the
Kaggle notebook session before creating a new external connection. A Kaggle
API token previously shared in chat should be revoked and replaced. Store any
new NVIDIA key only as a Kaggle Secret named `NVIDIA_API_KEY`.

### Current result
The integration code and separate private-kernel source are committed.
Operational status remains pending until GitHub Actions passes on the new
head, the Kaggle kernel executes to completion, and a real NVIDIA response
returns the expected marker.
