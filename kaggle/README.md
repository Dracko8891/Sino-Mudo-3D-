# Kaggle + Nemotron engineering lab

This integration is deliberately separate from the existing
`SINO_MUDO_ENGINEERING_LAB` notebook. The original notebook has not been
modified or overwritten.

## Repository module

- `tools/kaggle_nemotron/client.py`: standard-library HTTP client for the
  NVIDIA OpenAI-compatible chat-completions endpoint.
- `tests/test_nemotron_client.py`: mocked tests; no NVIDIA API key or paid
  inference is required.
- `kaggle/sino_mudo_nemotron_lab.py`: separate Kaggle kernel entry point.
- `kaggle/kernel-metadata.json`: private kernel metadata for that entry point.

## Local tests

From the repository root:

```bash
python -m unittest tests.test_nemotron_client -v
python -m unittest discover -s tests -p "test_*.py" -v
```

## Kaggle setup

1. Create a Kaggle Secret named `NVIDIA_API_KEY` containing the NVIDIA API
   key. Do not put the key in notebook cells, metadata, Git, or output files.
2. Open the `kaggle/` directory as the kernel source directory.
3. Inspect `kernel-metadata.json` and the script before publishing.
4. Run `kaggle kernels push -p ./kaggle` only when intentionally publishing
   this separate private kernel.
5. Monitor with `kaggle kernels status damiobruno/sino-mudo-nemotron-lab`.
   Download outputs only after the status is complete.

The runner clones the public project branch into a temporary directory, runs
the repository's Python unittest suite, and attempts one short Nemotron
connectivity check only when the Kaggle Secret is available. It writes
`sino_mudo_kaggle_report.json` to `/kaggle/working`.

A report status of `partial` means tests passed but the NVIDIA secret was not
configured or the live connectivity check did not establish a valid marker.
Only `nemotron.status=connected` with `marker_valid=true` is evidence of a
successful real API response.

## Safety and privacy

Do not send credentials, personal data, private assets, proprietary content,
or unreleased sensitive project material to the external model. The client
never logs the API key or HTTP response body on errors. The caller remains
responsible for reviewing prompt content before transmission.

No competition submission, dataset publication, or kernel push is performed
automatically by this repository code.


## Manual GitHub Actions runtime validation

The canonical runtime workflow is `.github/workflows/live_validation.yml`.
It is manual-only (`workflow_dispatch`) and runs one private Kaggle kernel
execution plus a fixed-marker NVIDIA inference check.

Required GitHub repository Actions secrets:

- `NVIDIA_API_KEY`: NVIDIA hosted inference key.
- `KAGGLE_USERNAME`: Kaggle account username.
- `KAGGLE_KEY`: Kaggle API token.

The NVIDIA job makes a real chat-completions request to
`https://integrate.api.nvidia.com/v1/chat/completions` using only a fixed
connectivity marker. It records HTTP status, latency and marker validation in
`artifacts/nemotron_live_check.json`, then uploads the report as a workflow
artifact. It does not send project source or private assets.

The Kaggle job validates metadata, pushes the private kernel, polls its status
until `COMPLETE` (or failure/timeout), and only then downloads the output
report. No `kaggle competitions submit`, dataset publication or Unreal build
is performed.

Important: GitHub's `workflow_dispatch` trigger requires the workflow file
to exist on the repository's default branch before the Actions UI/API can
dispatch it. This file is currently added to the PR branch only. Keep the PR
Draft; do not merge it merely to enable this workflow. A repository
administrator must separately decide whether to install the dispatch entry
point on the default branch or wait until the PR is approved and merged.

For the Kaggle kernel's own optional Nemotron request, the Kaggle account must
also have a Kaggle Secret named `NVIDIA_API_KEY`. GitHub Actions secrets are
not automatically injected into Kaggle's secret store. The separate NVIDIA
GitHub Actions job independently validates live inference with the GitHub
secret.

The connected GitHub integration cannot read repository secret values or
invoke workflow dispatch. Configure the three GitHub secrets through the
repository's Settings > Secrets and variables > Actions interface. Never paste
their values into chat, source code, notebook cells or logs.


## GitHub Actions remote validation

The canonical workflow is `.github/workflows/remote_validation.yml`. It
supports manual dispatch and a path-filtered push trigger on
`production/unreal-engine-foundation`.

Configure these repository Actions secrets without placing their values in
Git or chat:

- `NVIDIA_API_KEY`
- `KAGGLE_USERNAME`
- `KAGGLE_KEY`

The NVIDIA job makes a real marker-only request to
`https://integrate.api.nvidia.com/v1/chat/completions` using model
`nvidia/nemotron-3-ultra-550b-a55b`. It writes HTTP status, latency, returned
marker text and marker validation to `reports/nvidia_live.json`.

The Kaggle job pushes only the private kernel described by
`kaggle/kernel-metadata.json`, polls status until completion or timeout, and
downloads the kernel output only after Kaggle reports COMPLETE. Its sanitized
status and kernel test-log tail are written to `reports/kaggle_remote.json`.

The workflow commits these two reports to the selected branch. Report commits
do not match the workflow's push path filters, so they do not start a loop.
No competition submission, dataset publication or Unreal Engine build is
performed. GitHub Actions secrets are not injected into Kaggle; add
`NVIDIA_API_KEY` separately as a Kaggle Secret if the Kaggle runner should
also call Nemotron.
