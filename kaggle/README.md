# Kaggle + NVIDIA Nemotron engineering lab

The integration is isolated from the existing `SINO_MUDO_ENGINEERING_LAB`
notebook. That original notebook was not modified or overwritten.

## Components

- `tools/kaggle_nemotron/client.py`: standard-library NVIDIA chat-completions
  client with bounded retry, timeout, strict response validation and safe logs.
- `tools/kaggle_nemotron/live_check.py`: real marker-only HTTP inference
  probe. Reads only `os.environ.get("NVIDIA_API_KEY")`.
- `kaggle/sino_mudo_nemotron_lab.py`: separate Kaggle kernel runner.
- `kaggle/kernel-metadata.json`: private, CPU-only Kaggle kernel metadata.
- `tests/test_nemotron_client.py` and
  `tests/test_nemotron_live_check.py`: mocked client and live-check contract
  tests. These do not replace a real API request.
- `.github/workflows/remote_validation.yml`: remote validation workflow.

## GitHub Actions secrets

Configure these in repository Settings > Secrets and variables > Actions:

- `NVIDIA_API_KEY`: NVIDIA hosted inference credential.
- `KAGGLE_USERNAME`: Kaggle username.
- `KAGGLE_KEY`: Kaggle API credential.

Do not paste secret values into chat, source files, notebook cells, metadata,
or logs. GitHub Actions secrets are not automatically passed into Kaggle.
For Nemotron inference inside the Kaggle kernel, separately create a Kaggle
Secret named `NVIDIA_API_KEY`.

## Remote workflow

The workflow is `.github/workflows/remote_validation.yml`. It supports:

- `workflow_dispatch` with a Kaggle execution toggle and timeout selection.
- A push trigger restricted to validation source, metadata and workflow files
  on `production/unreal-engine-foundation`.

The NVIDIA probe sends only a fixed, non-sensitive marker to
`https://integrate.api.nvidia.com/v1/chat/completions` using model
`nvidia/nemotron-3-ultra-550b-a55b`. It records HTTP status, latency,
returned marker text and marker validation in
`reports/nvidia_live.json`.

The Kaggle job validates the private kernel metadata, runs
`kaggle kernels push`, polls `kaggle kernels status` until completion,
failure or timeout, and downloads outputs only after Kaggle reports
`COMPLETE`. The sanitized status, remote test report and kernel log tail are
written to `reports/kaggle_remote.json`.

At the end, both reports are committed to the selected branch and uploaded as
workflow artifacts. Report-only commits are excluded from the push path filter
to prevent recursive runs.

No `kaggle competitions submit`, dataset publication, or Unreal Engine 5.9
build is performed. No project source, private asset or credential is sent
to NVIDIA. Kaggle CLI output is captured and secret values are redacted before
being written to reports.

## Triggering while PR #23 remains Draft

GitHub requires a `workflow_dispatch` workflow to exist on the repository's
default branch before the Actions UI enables manual dispatch. This workflow
currently lives only on the PR branch, so the scoped push trigger is the
available way to execute it without merging or modifying `main`.

After adding the three GitHub Actions secrets, push a change to one of the
watched validation files on `production/unreal-engine-foundation`. The
workflow will run on that branch. The initial push run already occurred and
reported missing secrets; it did not authenticate to either service.

## Local Unreal acceptance

Unreal Engine 5.9 compilation, map generation, Editor validation and gameplay
checks remain local tasks. GitHub-hosted runners and Kaggle are not used to
build the Unreal Engine project.


## Telegram agent and separate GPU worker

A second, isolated asynchronous path is documented in
`docs/TELEGRAM_KAGGLE_AGENT.md`. It uses:

- `scripts/router.py` for Nemotron routing and immediate Telegram replies.
- `kaggle_job/` for a separate private GPU-enabled script kernel.
- `scripts/kaggle_callback.py` and
  `.github/workflows/kaggle_callback.yml` for validated callback records and
  Telegram notifications.
- `.github/workflows/kaggle_dispatch.yml` for serialized dispatch to the
  shared Kaggle kernel.

This does not replace or modify the existing CPU-only
`damiobruno/sino-mudo-nemotron-lab` kernel. The new worker currently
implements only the safe `json_fingerprint` baseline; it does not yet
implement a project-specific GPU workload. A Kaggle Secret named
`GH_CALLBACK_TOKEN` is required for the worker to call GitHub
`repository_dispatch`.

The dispatch and callback workflow files are on the Draft PR branch. GitHub
will not execute their `repository_dispatch` triggers until the workflow
definitions also exist on the repository default branch. No change to
`main` or PR merge was performed.
