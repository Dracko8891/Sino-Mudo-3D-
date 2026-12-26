"""Kaggle runner for the Sino Mudo engineering integration.

This is a separate kernel entry point. It does not edit or replace the user's
existing SINO_MUDO_ENGINEERING_LAB notebook.
"""
from __future__ import annotations

import json
import os
import subprocess
import sys
import tempfile
from datetime import datetime, timezone
from pathlib import Path

REPOSITORY = "https://github.com/Dracko8891/Sino-Mudo-3D-.git"
BRANCH = "production/unreal-engine-foundation"
EXPECTED_MARKER = "SINO_MUDO_NEMOTRON_OK"


def run_command(args: list[str], *, cwd: Path | None = None, timeout: int = 180):
    """Run a subprocess without allowing timeouts or missing executables to abort reporting."""
    try:
        result = subprocess.run(
            args,
            cwd=cwd,
            capture_output=True,
            text=True,
            timeout=timeout,
            check=False,
        )
        return result, None
    except subprocess.TimeoutExpired:
        return None, "timeout"
    except OSError:
        return None, "command_unavailable"


def load_nvidia_secret() -> bool:
    if os.environ.get("NVIDIA_API_KEY"):
        return True
    try:
        from kaggle_secrets import UserSecretsClient
        value = UserSecretsClient().get_secret("NVIDIA_API_KEY")
        if value and value.strip():
            os.environ["NVIDIA_API_KEY"] = value.strip()
            return True
    except Exception:
        # Secret absence/permission errors must not print values or notebook internals.
        return False
    return False


def main() -> int:
    report = {
        "project": "Sino Mudo",
        "generated_at": datetime.now(timezone.utc).isoformat(),
        "branch": BRANCH,
        "repository": REPOSITORY,
        "tests": {"status": "not_started"},
        "nemotron": {"status": "not_started"},
    }

    with tempfile.TemporaryDirectory(prefix="sino-mudo-kaggle-") as temp_dir:
        checkout = Path(temp_dir) / "repository"
        clone, clone_error = run_command(
            ["git", "clone", "--depth", "1", "--branch", BRANCH, REPOSITORY, str(checkout)],
            timeout=180,
        )
        if clone_error or clone.returncode != 0:
            report["tests"] = {
                "status": "checkout_timeout" if clone_error == "timeout" else "checkout_unavailable" if clone_error else "checkout_failed",
                "return_code": clone.returncode if clone else None,
            }
            report["nemotron"] = {"status": "not_attempted"}
            return write_report(report, 2)

        revision_result, revision_error = run_command(
            ["git", "rev-parse", "HEAD"],
            cwd=checkout,
            timeout=30,
        )
        if revision_error or revision_result.returncode != 0:
            report["tests"] = {
                "status": "revision_timeout" if revision_error == "timeout" else "revision_unavailable" if revision_error else "revision_failed",
                "return_code": revision_result.returncode if revision_result else None,
            }
            report["nemotron"] = {"status": "not_attempted"}
            return write_report(report, 2)
        report["revision"] = revision_result.stdout.strip()

        tests, tests_error = run_command(
            [
                sys.executable, "-m", "unittest", "discover",
                "-s", "tests", "-p", "test_*.py", "-v",
            ],
            cwd=checkout,
            timeout=600,
        )
        if tests_error:
            report["tests"] = {
                "status": "timeout" if tests_error == "timeout" else "execution_unavailable",
                "error_type": "TimeoutExpired" if tests_error == "timeout" else "OSError",
                "output_tail": "",
            }
        else:
            report["tests"] = {
                "status": "passed" if tests.returncode == 0 else "failed",
                "return_code": tests.returncode,
                "output_tail": (tests.stdout + "\n" + tests.stderr)[-8000:],
            }

        if load_nvidia_secret():
            try:
                sys.path.insert(0, str(checkout))
                from tools.kaggle_nemotron import NemotronClient
                answer = NemotronClient(timeout=90, max_retries=1).ask(
                    "Reply with exactly this marker and nothing else: " + EXPECTED_MARKER,
                    system="You are performing a connectivity check. Follow the requested output exactly.",
                    max_tokens=32,
                    temperature=0,
                )
                report["nemotron"] = {
                    "status": "connected" if answer.strip() == EXPECTED_MARKER else "unexpected_response",
                    "model": "nvidia/nemotron-3-ultra-550b-a55b",
                    "marker_valid": answer.strip() == EXPECTED_MARKER,
                }
            except Exception as exc:
                report["nemotron"] = {
                    "status": "failed",
                    "error_type": type(exc).__name__,
                }
        else:
            report["nemotron"] = {"status": "not_configured"}

    if report["tests"]["status"] != "passed":
        report["status"] = "failed"
        return write_report(report, 2)

    report["status"] = (
        "passed" if report["nemotron"]["status"] == "connected" else "partial"
    )
    return write_report(report, 0)


def write_report(report: dict, exit_code: int) -> int:
    output_dir = Path("/kaggle/working")
    if not output_dir.exists():
        output_dir = Path.cwd()
    output_dir.mkdir(parents=True, exist_ok=True)
    output_file = output_dir / "sino_mudo_kaggle_report.json"
    output_file.write_text(
        json.dumps(report, ensure_ascii=False, indent=2, allow_nan=False) + "\n",
        encoding="utf-8",
    )
    print(json.dumps(report, ensure_ascii=False, indent=2, allow_nan=False))
    print(f"REPORT_FILE={output_file}")
    return exit_code


if __name__ == "__main__":
    raise SystemExit(main())
