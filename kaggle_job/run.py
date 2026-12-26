from __future__ import annotations

import datetime as dt
import json
import os
import re
import time
import urllib.error
import urllib.request
from pathlib import Path
from typing import Any

from pbr_generator import generate_material_set, validate_config


NVIDIA_ENDPOINT = "https://integrate.api.nvidia.com/v1/chat/completions"
NVIDIA_MODEL = "nvidia/nemotron-3-ultra-550b-a55b"


def load_secret(secret_name: str, env_name: str) -> str:
    try:
        from kaggle_secrets import UserSecretsClient
        value = UserSecretsClient().get_secret(secret_name)
        if value:
            return value.strip()
    except Exception:
        pass
    return os.environ.get(env_name, "").strip()


def load_github_callback_token() -> str:
    return load_secret("GH_CALLBACK_TOKEN", "GH_CALLBACK_TOKEN")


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
        request = urllib.request.Request(url, data=data, headers=req_headers, method="POST")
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


def call_nemotron_review(metrics: dict[str, Any]) -> dict[str, Any]:
    api_key = load_secret("NVIDIA_API_KEY", "NVIDIA_API_KEY")
    if not api_key:
        return {"status": "missing_secret", "model": NVIDIA_MODEL, "http_status": None, "latency_ms": None}

    prompt = {
        "task": "Review the metadata of a procedurally generated PBR material batch for the Sino Mudo game.",
        "constraints": [
            "Do not claim to have inspected image pixels; only metadata is provided.",
            "Do not invent measurements or quality results.",
            "Return concise JSON with risks and recommended visual QA checks.",
        ],
        "measured_runtime_metrics": metrics,
    }
    request = urllib.request.Request(
        NVIDIA_ENDPOINT,
        data=json.dumps({
            "model": NVIDIA_MODEL,
            "temperature": 0.2,
            "max_tokens": 500,
            "messages": [
                {"role": "system", "content": "You are a cautious technical art QA reviewer. Return valid JSON only."},
                {"role": "user", "content": json.dumps(prompt, ensure_ascii=False)},
            ],
        }).encode("utf-8"),
        headers={
            "Authorization": f"Bearer {api_key}",
            "Content-Type": "application/json",
            "Accept": "application/json",
        },
        method="POST",
    )
    started = time.monotonic()
    try:
        with urllib.request.urlopen(request, timeout=90) as response:
            body = json.loads(response.read().decode("utf-8"))
            content = body["choices"][0]["message"]["content"]
            return {
                "status": "connected",
                "model": NVIDIA_MODEL,
                "http_status": int(response.status),
                "latency_ms": round((time.monotonic() - started) * 1000, 2),
                "review": str(content)[:3000],
            }
    except urllib.error.HTTPError as exc:
        return {
            "status": "http_error",
            "model": NVIDIA_MODEL,
            "http_status": int(exc.code),
            "latency_ms": round((time.monotonic() - started) * 1000, 2),
        }
    except Exception as exc:
        return {
            "status": "request_error",
            "model": NVIDIA_MODEL,
            "http_status": None,
            "latency_ms": round((time.monotonic() - started) * 1000, 2),
            "error_type": type(exc).__name__,
        }


def process_batch(
    inputs: dict[str, Any],
    deadline: float,
) -> tuple[list[dict[str, Any]], dict[str, Any], str]:
    operation = str(inputs.get("operation") or "")
    if operation != "generate_pbr_materials":
        raise ValueError(
            "Única operação GPU implementada: generate_pbr_materials. "
            "Tarefas diferentes não serão simuladas."
        )
    config = validate_config(inputs)
    results, metrics = generate_material_set(
        config=config,
        output_dir=Path("sino_mudo_pbr"),
        deadline=deadline,
    )
    return results, metrics, "completed"


def main() -> int:
    started = time.monotonic()
    report: dict[str, Any] = {
        "job_id": None,
        "status": "failed",
        "summary": "Worker não concluiu.",
        "metrics": {},
        "nvidia_inference": {"status": "not_attempted"},
    }
    plan: dict[str, Any] = {}
    callback_error: str | None = None
    results: list[dict[str, Any]] = []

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
            "summary": (
                f"Gerados {metrics['output_files']} mapas PBR para "
                f"{metrics['materials_generated']} materiais em {metrics['resolution']} px."
            ),
            "metrics": metrics,
        })
        report["nvidia_inference"] = call_nemotron_review(metrics)
        report["metrics"]["nvidia_status"] = report["nvidia_inference"]["status"]
        if report["nvidia_inference"].get("http_status") is not None:
            report["metrics"]["nvidia_http_status"] = report["nvidia_inference"]["http_status"]
        if report["nvidia_inference"].get("latency_ms") is not None:
            report["metrics"]["nvidia_latency_ms"] = report["nvidia_inference"]["latency_ms"]
    except Exception as exc:
        report["status"] = "failed"
        report["summary"] = f"Falha no worker: {type(exc).__name__}: {str(exc)[:300]}"

    report["metrics"]["elapsed_seconds"] = round(time.monotonic() - started, 3)
    output_payload = {
        **report,
        "finished_at": dt.datetime.now(dt.timezone.utc).isoformat(),
        "results": results,
    }
    Path("output_result.json").write_text(
        json.dumps(output_payload, ensure_ascii=False, indent=2, allow_nan=False),
        encoding="utf-8",
    )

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

    report["callback_status"] = "failed" if callback_error else "sent"
    if callback_error:
        report["callback_error_type"] = callback_error

    Path("worker_report.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2, allow_nan=False),
        encoding="utf-8",
    )
    print(json.dumps(report, ensure_ascii=False))
    callback_required = os.environ.get("CALLBACK_REQUIRED", "false").strip().lower() == "true"
    return 0 if report["status"] == "completed" and (not callback_required or not callback_error) else 1


if __name__ == "__main__":
    raise SystemExit(main())
