# Telegram → NVIDIA router → Kaggle worker

This is an isolated asynchronous task path. It does not replace the existing
CPU-only Nemotron engineering kernel in `kaggle/`. Each GPU job gets its own
plan file and private Kaggle kernel slug; no shared `task_plan.json` is reused.

## Components

- `scripts/router.py`: validates an incoming Telegram command payload, asks
  NVIDIA Nemotron for a structured route, replies immediately for `light`
  tasks, or writes `kaggle_job/task_plan.json` for a GPU task.
- `kaggle_job/kernel-metadata.json` and `kaggle_job/run.py`: separate private
  GPU-enabled Kaggle script kernel. The task plan is packaged with the kernel
  push, so the worker does not depend on GitHub Actions secrets being injected
  into Kaggle.
- `scripts/kaggle_callback.py`: validates callback identifiers and metrics,
  writes a compact result record, then notifies the originating Telegram chat.
- `.github/workflows/kaggle_dispatch.yml`: builds a unique task directory
  and Kaggle kernel ID per job, pushes the worker, and waits for a terminal
  kernel state. Independent dispatches cannot overwrite one another's plan.
- `.github/workflows/kaggle_callback.yml`: receives `kaggle-done`, checks
  out the target PR branch and persists the callback record with bounded
  fetch/rebase/push retries.

## Incoming Telegram event contract

A Telegram webhook adapter or trusted bot service must call GitHub's
`repository_dispatch` endpoint with event type `telegram-command` and a
`client_payload` object similar to:

```json
{
  "command": "/gpu process the requested batch",
  "mode": "auto",
  "chat_id": 123456789,
  "message_id": 42
}
```

For a direct route, use `/light your question`; for a forced GPU route, use
`/gpu your batch task`. The adapter must authenticate Telegram's webhook
secret and must not forward arbitrary untrusted chat IDs. This repository
contains the workflow receiver and router, not a publicly hosted Telegram
webhook server.

## Required secrets

GitHub Actions repository secrets:

- `NVIDIA_API_KEY`: NVIDIA NIM inference key used by the router.
- `TG_BOT_TOKEN`: Telegram bot token for immediate and callback messages.
- `KAGGLE_USERNAME` and `KAGGLE_KEY`: Kaggle CLI credentials used by the
  dispatch workflow.

Kaggle account secret:

- `GH_CALLBACK_TOKEN`: fine-grained GitHub token with
  `Contents: read and write` plus permission to create repository
  `repository_dispatch` events for this repository. It is loaded through
  `kaggle_secrets.UserSecretsClient`; it is never committed or passed from
  GitHub Actions into the kernel.

Do not put any token in `task_plan.json`, workflow inputs, source files or
logs. Rotate any token previously exposed in chat or browser URLs.

## Important GitHub dispatch constraint

GitHub only runs `repository_dispatch` workflows when their workflow files
exist on the repository's default branch. These workflow definitions are
currently part of PR #23's Draft branch. Therefore, they are implemented and
CI-testable but will not receive real `repository_dispatch` events until the
workflow files are present on the default branch. No changes to `main` and no
PR merge were made as part of this integration.

The dispatch workflow checks out
`production/unreal-engine-foundation` explicitly. Callback records are also
written to that branch, not to `main`.

## Worker capability boundary

The current worker implements a bounded `json_fingerprint` batch operation:
it validates JSON-serializable items and computes SHA-256 fingerprints. It
does not yet implement the project's domain-specific GPU workload or load a
machine-learning model. The Kaggle kernel is GPU-enabled, but enabling a GPU
does not itself make CPU-oriented Python code use it. An explicit workload
adapter must be added and tested before claiming GPU acceleration.

The worker rejects unknown operations and missing batch input instead of
returning a fabricated successful result. It enforces a runtime deadline,
writes `output_result.json` and `worker_report.json`, and sends the callback
through the Kaggle Secret.

## Validation

Run locally:

```bash
python -m pip install "pydantic>=2,<3"
python -m py_compile scripts/router.py scripts/kaggle_callback.py kaggle_job/run.py
python -m unittest tests.test_agent_router_contract tests.test_kaggle_worker tests.test_kaggle_callback
```

GitHub Actions runs the complete repository test suite. These tests validate
routing contracts, callback sanitation, bounded worker behavior and source
syntax. They do not send live Telegram/NVIDIA requests or push a Kaggle kernel.

No competition submission, dataset publication, Unreal build or changes to
Unreal assets/maps are performed by this subsystem.
