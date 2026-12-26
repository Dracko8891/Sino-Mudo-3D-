from __future__ import annotations

import datetime as dt
import hashlib
import json
import os
import re
import time
import urllib.error
import urllib.request
from pathlib import Path
from typing import Any


def load_github_callback_token() -> str:
    """Read the token from Kaggle Secrets; never place it in the kernel source."""
    try:
        from kaggle_secrets import UserSecretsClient
        return UserSecretsClient().get_secret("GH_CALLBACK_TOKEN").strip()
    except Exception:
        return os.environ.get("GH_CALLBACK_TOKEN", "").strip()


def load_plan() -> dict[str, Any]:
    candidates = [
        Path(os.environ["TASK_PLAN_PATH"]) if os.environ.get("TASK_PLAN_PATH") else None,
        Path(__file__).resolve().with_name("task_plan.json"),
        Path.cwd() / "task_plan.json",
        Path("/kaggle/input/task_plan.json"),
    ]
    for candidate in candidates:
        if candidate and candidate.is_file():
            data = json.loads(candidate.read_text(encoding="utf-8"))
            if isinstance(data, dict):
                return data
    raise FileNotFoundError("task_plan.json não foi incluído no pacote do kernel.")


def post_json_with_retry(
    url: str,
    payload: dict[str, Any],
    headers: dict[str, str],
    retries: int = 4,
) -> None:
    data = json.dumps(payload, ensure_ascii=False, allow_nan=False).encode("utf-8")
    req_headers = {"Content-Type": "application/json", **headers}
    for attempt in range(retries + 1):
        request = urllib.request.Request(
            url, data=data, headers=req_headers, method="POST"
        )
        try:
            with urllib.request.urlopen(request, timeout=30):
                return
        except urllib.error.HTTPError as exc:
            if exc.code in (429, 500, 502, 503, 504) and attempt < retries:
                time.sleep(min(60, 2**attempt))
                continue
            raise RuntimeError(f"GitHub callback rejeitado (HTTP {exc.code}).") from None
        except (urllib.error.URLError, TimeoutError):
            if attempt >= retries:
                raise RuntimeError("Falha de rede ao enviar callback GitHub.") from None
            time.sleep(min(60, 2**attempt))


def process_batch(inputs: dict[str, Any], deadline: float) -> tuple[list[dict[str, Any]], dict[str, Any], str]:
    """Safe baseline processor: validates and fingerprints JSON items.

    Project-specific GPU workloads must be registered here explicitly. This
    baseline does not pretend to run an unspecified model or GPU computation.
    """
    operation = str(inputs.get("operation") or "json_fingerprint")
    if operation != "json_fingerprint":
        raise ValueError(f"Operação não implementada no worker: {operation}")

    items = inputs.get("items")
    if not isinstance(items, list):
        raise ValueError("inputs.items precisa ser uma lista para processamento em lote.")

    results: list[dict[str, Any]] = []
    for index, item in enumerate(items, start=1):
        if time.monotonic() >= deadline:
            return results, {"items_processed": len(results), "items_total": len(items)}, "partial_timeout"
        serialized = json.dumps(
            item, ensure_ascii=False, sort_keys=True, separators=(",", ":"), allow_nan=False
        ).encode("utf-8")
        results.append({
            "index": index,
            "sha256": hashlib.sha256(serialized).hexdigest(),
            "valid_json": True,
        })
    return results, {"items_processed": len(results), "items_total": len(items)}, "completed"


def main() -> int:
    started = time.monotonic()
    report: dict[str, Any] = {
        "job_id": None,
        "status": "failed",
        "summary": "Worker não concluiu.",
        "metrics": {"items_processed": 0},
    }
    plan: dict[str, Any] = {}
    callback_error: str | None = None

    try:
        plan = load_plan()
        job_id = str(plan.get("job_id") or "")
        if not re.fullmatch(r"[A-Za-z0-9_-]{8,64}", job_id):
            raise ValueError("job_id ausente ou inválido.")
        report["job_id"] = job_id

        max_runtime = int(plan.get("max_runtime_sec") or 3600)
        if not 30 <= max_runtime <= 43200:
            raise ValueError("max_runtime_sec fora do intervalo permitido.")
        inputs = plan.get("inputs") or {}
        if not isinstance(inputs, dict):
            raise ValueError("inputs precisa ser um objeto.")
        deadline = started + max_runtime * 0.9

        results, metrics, status = process_batch(inputs, deadline)
        report.update({
            "status": status,
            "summary": f"Lote processado: {metrics['items_processed']}/{metrics['items_total']} itens.",
            "metrics": metrics,
        })
        output_path = Path("output_result.json")
        output_path.write_text(
            json.dumps(
                {
                    **report,
                    "finished_at": dt.datetime.now(dt.timezone.utc).isoformat(),
                    "results": results,
                },
                ensure_ascii=False,
                indent=2,
                allow_nan=False,
            ),
            encoding="utf-8",
        )
    except Exception as exc:
        report["status"] = "failed"
        report["summary"] = f"Falha no worker: {type(exc).__name__}: {str(exc)[:300]}"

    report["metrics"]["elapsed_seconds"] = round(time.monotonic() - started, 3)

    telegram = plan.get("telegram") or {}
    repo = str(telegram.get("repo") or os.environ.get("GH_REPO_FULL") or "").strip()
    token = load_github_callback_token()
    if repo and token and re.fullmatch(r"[A-Za-z0-9_.-]+/[A-Za-z0-9_.-]+", repo):
        try:
            post_json_with_retry(
                f"https://api.github.com/repos/{repo}/dispatches",
                payload={
                    "event_type": "kaggle-done",
                    "client_payload": {
                        "job_id": report.get("job_id") or "unknown-job",
                        "status": report["status"],
                        "summary": report["summary"],
                        "metrics": report["metrics"],
                        "chat_id": telegram.get("chat_id"),
                        "message_id": telegram.get("message_id"),
                        "target_ref": telegram.get("target_ref", "production/unreal-engine-foundation"),
                    },
                },
                headers={
                    "Authorization": f"Bearer {token}",
                    "Accept": "application/vnd.github+json",
                    "User-Agent": "sino-mudo-kaggle-callback",
                },
            )
        except Exception as exc:
            callback_error = type(exc).__name__
    else:
        callback_error = "callback_credentials_or_repository_missing"

    if callback_error:
        report["callback_status"] = "failed"
        report["callback_error_type"] = callback_error
    else:
        report["callback_status"] = "sent"

    Path("worker_report.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2, allow_nan=False),
        encoding="utf-8",
    )
    print(json.dumps(report, ensure_ascii=False))
    return 0 if report["status"] == "completed" and not callback_error else 1


if __name__ == "__main__":
    raise SystemExit(main())
