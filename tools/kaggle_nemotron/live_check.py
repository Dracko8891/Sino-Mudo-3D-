"""Real NVIDIA Nemotron inference probe for CI.

Only a fixed, non-sensitive marker is sent. The report contains HTTP status,
latency and returned marker text. Credentials and raw error bodies are never
written or printed.
"""
from __future__ import annotations

import json
import os
import socket
import time
import urllib.error
import urllib.request
from datetime import datetime, timezone
from pathlib import Path

ENDPOINT = "https://integrate.api.nvidia.com/v1/chat/completions"
MODEL = "nvidia/nemotron-3-ultra-550b-a55b"
MARKER = "SINO_MUDO_NEMOTRON_HTTP_OK"


def run_check(api_key: str | None, opener=urllib.request.urlopen) -> dict:
    if not api_key or not api_key.strip():
        raise RuntimeError("NVIDIA_API_KEY is not configured.")

    payload = {
        "model": MODEL,
        "messages": [
            {"role": "system", "content": "Connectivity test. Return exactly the requested marker."},
            {"role": "user", "content": f"Return exactly: {MARKER}"},
        ],
        "temperature": 0,
        "max_tokens": 32,
    }
    request = urllib.request.Request(
        ENDPOINT,
        data=json.dumps(payload).encode("utf-8"),
        headers={
            "Authorization": f"Bearer {api_key.strip()}",
            "Content-Type": "application/json",
            "Accept": "application/json",
        },
        method="POST",
    )

    started = time.perf_counter()
    result = {
        "timestamp_utc": datetime.now(timezone.utc).isoformat(),
        "endpoint": ENDPOINT,
        "model": MODEL,
        "http_status": None,
        "latency_ms": None,
        "response_text": None,
        "marker_valid": False,
        "status": "failed",
    }
    try:
        with opener(request, timeout=120) as response:
            raw = response.read()
            result["http_status"] = int(response.status)
        result["latency_ms"] = round((time.perf_counter() - started) * 1000, 2)
        data = json.loads(raw.decode("utf-8"))
        content = data["choices"][0]["message"]["content"]
        if isinstance(content, str):
            result["response_text"] = content.strip()[:1000]
            result["marker_valid"] = content.strip() == MARKER
        result["status"] = (
            "connected"
            if result["http_status"] == 200 and result["marker_valid"]
            else "invalid_response"
        )
    except urllib.error.HTTPError as exc:
        result["http_status"] = int(exc.code)
        result["latency_ms"] = round((time.perf_counter() - started) * 1000, 2)
        result["error_type"] = "HTTPError"
    except (TimeoutError, socket.timeout, urllib.error.URLError, OSError) as exc:
        result["latency_ms"] = round((time.perf_counter() - started) * 1000, 2)
        result["error_type"] = type(exc).__name__
    except (UnicodeDecodeError, json.JSONDecodeError, KeyError, IndexError, TypeError):
        result["latency_ms"] = round((time.perf_counter() - started) * 1000, 2)
        result["error_type"] = "InvalidResponse"
    return result


def main() -> int:
    api_key = os.environ.get("NVIDIA_API_KEY")
    result = run_check(api_key)
    output = Path(os.environ.get("NVIDIA_REPORT_PATH", "reports/nvidia_live.json"))
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(
        json.dumps(result, indent=2, ensure_ascii=False, allow_nan=False) + "\n",
        encoding="utf-8",
    )
    print(
        "NVIDIA live check: "
        f"status={result['status']} "
        f"http_status={result['http_status']} "
        f"latency_ms={result['latency_ms']} "
        f"marker_valid={result['marker_valid']}"
    )
    return 0 if result["status"] == "connected" else 1


if __name__ == "__main__":
    raise SystemExit(main())
