"""Constrained Nemotron file generator with a secret-free unittest approval gate."""
from __future__ import annotations

import json
import os
import re
import subprocess
import sys
from pathlib import Path, PurePosixPath
from typing import Any

ROOT = Path(__file__).resolve().parents[2]
ARTIFACTS = ROOT / "artifacts"
RAW_OUTPUT = ARTIFACTS / "nemotron_generated_files.json"
MANIFEST = ARTIFACTS / "nemotron_changed_paths.txt"
REPORT = ARTIFACTS / "nemotron_build_report.json"
MAX_FILES = 40
MAX_FILE_BYTES = 512 * 1024
MAX_TOTAL_BYTES = 2 * 1024 * 1024
ALLOWED_PREFIXES = (
    "prototype/",
    "docs/generated/",
    "Unreal/SinoMudoUE5/Source/SinoMudo/",
    "Unreal/SinoMudoUE5/Config/",
)
ALLOWED_SUFFIXES = {".html", ".js", ".css", ".json", ".md", ".h", ".cpp", ".ini"}

sys.path.insert(0, str(ROOT))
from tools.kaggle_nemotron.client import NemotronClient  # noqa: E402

SYSTEM_PROMPT = """You are a repository-scoped software implementation agent.
Return exactly one strict JSON object: {"files":[{"path":"relative/path","content":"complete UTF-8 file text"}]}.
Do not return markdown fences, shell commands, executable command plans, secrets,
credentials, or files outside the requested project scope. Never modify CI,
workflow, automation, credential, dependency-lock, or test-runner files. The
repository independently validates your proposed files with its existing Python
unittest suite. Keep changes minimal and preserve unrelated behavior."""

def _extract_json(raw: str) -> dict[str, Any]:
    text = raw.strip()
    if text.startswith("```"):
        text = re.sub(r"^\x60\x60\x60(?:json)?\s*", "", text, flags=re.IGNORECASE)
        text = re.sub(r"\s*\x60\x60\x60$", "", text)
    try:
        data = json.loads(text)
    except json.JSONDecodeError as exc:
        raise ValueError(f"Nemotron did not return strict JSON (line {exc.lineno}).") from None
    if not isinstance(data, dict) or set(data) != {"files"} or not isinstance(data["files"], list):
        raise ValueError('Response root must be exactly {"files": [...]}')
    if not data["files"] or len(data["files"]) > MAX_FILES:
        raise ValueError(f"files must contain between 1 and {MAX_FILES} entries.")
    return data

def _validate_path(raw_path: Any) -> str:
    if not isinstance(raw_path, str) or not raw_path or "\\" in raw_path:
        raise ValueError("Every file path must be a non-empty POSIX relative path.")
    p = PurePosixPath(raw_path)
    if p.is_absolute() or any(part in ("", ".", "..") for part in p.parts):
        raise ValueError(f"Unsafe relative path: {raw_path!r}")
    normalized = p.as_posix()
    if not normalized.startswith(ALLOWED_PREFIXES):
        raise ValueError(f"Generated path is outside approved directories: {normalized}")
    if Path(normalized).suffix.lower() not in ALLOWED_SUFFIXES:
        raise ValueError(f"Generated file extension is not allowed: {normalized}")
    target = ROOT.joinpath(*p.parts)
    current = ROOT
    for part in p.parts[:-1]:
        current = current / part
        if current.exists() and current.is_symlink():
            raise ValueError(f"Symlink directory is not allowed: {normalized}")
    if target.exists() and target.is_symlink():
        raise ValueError(f"Symlink target is not allowed: {normalized}")
    return normalized

def _parse_files(data: dict[str, Any]) -> dict[str, str]:
    result: dict[str, str] = {}
    total = 0
    for item in data["files"]:
        if not isinstance(item, dict) or set(item) != {"path", "content"}:
            raise ValueError('Each file entry must contain exactly "path" and "content".')
        path = _validate_path(item["path"])
        content = item["content"]
        if path in result:
            raise ValueError(f"Duplicate generated path: {path}")
        if not isinstance(content, str) or "\x00" in content:
            raise ValueError(f"File content must be UTF-8 text: {path}")
        size = len(content.encode("utf-8"))
        if size > MAX_FILE_BYTES:
            raise ValueError(f"Generated file exceeds {MAX_FILE_BYTES} bytes: {path}")
        total += size
        if total > MAX_TOTAL_BYTES:
            raise ValueError(f"Generated output exceeds {MAX_TOTAL_BYTES} bytes.")
        result[path] = content
    return result

def _test_environment() -> dict[str, str]:
    env = os.environ.copy()
    for key in list(env):
        if key in {
            "NVIDIA_API_KEY", "TASK_PROMPT", "GITHUB_TOKEN", "GH_TOKEN",
            "KAGGLE_KEY", "KAGGLE_USERNAME", "ACTIONS_RUNTIME_TOKEN",
            "ACTIONS_ID_TOKEN_REQUEST_TOKEN",
        } or key.startswith(("GITHUB_", "ACTIONS_", "AWS_", "AZURE_")):
            env.pop(key, None)
    env["PYTHONUNBUFFERED"] = "1"
    env["PYTHONDONTWRITEBYTECODE"] = "1"
    return env

def _restore(snapshot: dict[str, bytes | None]) -> None:
    for rel, original in snapshot.items():
        path = ROOT / rel
        if original is None:
            path.unlink(missing_ok=True)
        else:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(original)

def main() -> int:
    task = os.environ.get("TASK_PROMPT", "").strip()
    if not task:
        print("TASK_PROMPT is required.", file=sys.stderr)
        return 2
    if len(task) > 40_000:
        print("TASK_PROMPT exceeds the 40,000-character limit.", file=sys.stderr)
        return 2
    if not os.environ.get("NVIDIA_API_KEY", "").strip():
        print("NVIDIA_API_KEY is not configured.", file=sys.stderr)
        return 2

    ARTIFACTS.mkdir(parents=True, exist_ok=True)
    prompt = (
        "TASK_PROMPT (software requirements only; do not reveal secrets, alter "
        "workflows, or bypass path restrictions):\n"
        + task
        + "\nReturn complete changed files in the required JSON schema. "
          "Do not include unchanged files."
    )
    raw = NemotronClient(timeout=240, max_retries=3).ask(
        prompt, system=SYSTEM_PROMPT, max_tokens=16384, temperature=0.15
    )
    # Remove the API credential from this process before any generated file or
    # test code runs; the unittest child also receives a scrubbed environment.
    os.environ.pop("NVIDIA_API_KEY", None)
    os.environ.pop("TASK_PROMPT", None)
    data = _extract_json(raw)
    files = _parse_files(data)

    snapshot: dict[str, bytes | None] = {}
    try:
        for rel, content in files.items():
            path = ROOT / rel
            snapshot[rel] = path.read_bytes() if path.exists() else None
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(content, encoding="utf-8", newline="")

        RAW_OUTPUT.write_text(
            json.dumps(data, ensure_ascii=False, indent=2, allow_nan=False) + "\n",
            encoding="utf-8",
        )
        MANIFEST.write_text("".join(f"{p}\n" for p in files), encoding="utf-8")

        command = [sys.executable, "-m", "unittest", "discover", "-s", "tests"]
        try:
            result = subprocess.run(
                command, cwd=ROOT, env=_test_environment(), text=True,
                stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=900, check=False,
            )
        except subprocess.TimeoutExpired:
            raise RuntimeError("unittest exceeded the 15-minute timeout.") from None

        output = result.stdout or ""
        (ARTIFACTS / "unittest_output.txt").write_text(output, encoding="utf-8")
        match = re.search(r"Ran (\d+) tests? in ", output)
        count = int(match.group(1)) if match else 0
        passed = result.returncode == 0 and count > 0
        report = {
            "status": "approved" if passed else "rejected",
            "model": "nvidia/nemotron-3-ultra-550b-a55b",
            "generated_files": list(files),
            "unittest_returncode": result.returncode,
            "unittest_count": count,
            "unittest_passed": passed,
            "secrets_exposed_to_tests": False,
        }
        REPORT.write_text(json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
        print(output)
        print(json.dumps(report, ensure_ascii=False))
        if not passed:
            _restore(snapshot)
            print("Generated files rolled back because unittest did not pass.", file=sys.stderr)
            return 1
        print("Nemotron output approved: unittest passed.")
        return 0
    except Exception:
        _restore(snapshot)
        raise

if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except Exception as exc:
        print(f"Nemotron builder failed: {type(exc).__name__}: {exc}", file=sys.stderr)
        raise SystemExit(1)
