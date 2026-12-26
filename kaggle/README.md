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
