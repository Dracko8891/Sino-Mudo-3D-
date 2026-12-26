"""Real NVIDIA hosted-inference connectivity check for GitHub Actions.

Writes a small, credential-free JSON record. Never logs the API key or response
body. This is a real API call, not a DNS or homepage availability probe.
"""
from __future__ import annotations

import json
import os
import time
import urllib.error
import urllib.request
from datetime import datetime, timezone
from pathlib import Path

ENDPOINT = "https://integrate.api.nvidia.com/v1/chat/completions"
MODEL = "nvidia/nemotron-3-ultra-550b-a55b"
MARKER = "SINO_MUDO_NEMOTRON_HTTP_OK"


def run_check(api_key: str, opener=urllib.request.urlopen) -> dict:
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
        result["marker_valid"] = isinstance(content, str) and content.strip() == MARKER
        result["status"] = "connected" if result["http_status"] == 200 and result["marker_valid"] else "invalid_response"
    except urllib.error.HTTPError as exc:
        result["http_status"] = int(exc.code)
        result["latency_ms"] = round((time.perf_counter() - started) * 1000, 2)
        result["error_type"] = "HTTPError"
    except (TimeoutError, urllib.error.URLError, OSError) as exc:
        result["latency_ms"] = round((time.perf_counter() - started) * 1000, 2)
        result["error_type"] = type(exc).__name__
    except (UnicodeDecodeError, json.JSONDecodeError, KeyError, IndexError, TypeError):
        result["latency_ms"] = round((time.perf_counter() - started) * 1000, 2)
        result["error_type"] = "InvalidResponse"
    return result


def main() -> int:
    api_key = os.environ.get("NVIDIA_API_KEY", "")
    result = run_check(api_key)
    output = Path(os.environ.get("GITHUB_WORKSPACE", ".")) / "artifacts" / "nemotron_live_check.json"
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(json.dumps(result, indent=2, ensure_ascii=False, allow_nan=False) + "\n", encoding="utf-8")
    print(json.dumps(result, indent=2, ensure_ascii=False, allow_nan=False))
    return 0 if result["status"] == "connected" else 1


if __name__ == "__main__":
    raise SystemExit(main())
