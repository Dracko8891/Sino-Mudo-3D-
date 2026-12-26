from __future__ import annotations

import datetime as dt
import json
import os
import re
import urllib.error
import urllib.request
from pathlib import Path
from typing import Any


def safe_job_id(value: Any) -> str:
    job_id = str(value or "")
    if not re.fullmatch(r"[A-Za-z0-9_-]{8,64}", job_id):
        raise ValueError("job_id ausente ou inválido.")
    return job_id


def normalize_payload(payload: dict[str, Any]) -> dict[str, Any]:
    job_id = safe_job_id(payload.get("job_id"))
    status = str(payload.get("status") or "unknown")
    if status not in {"completed", "partial_timeout", "failed"}:
        status = "unknown"
    summary = str(payload.get("summary") or "")[:1000]
    metrics = payload.get("metrics") or {}
    if not isinstance(metrics, dict):
        metrics = {}
    # Keep only scalar numeric metrics; never persist arbitrary callback objects.
    clean_metrics: dict[str, int | float | str | bool] = {}
    for key, value in metrics.items():
        if re.fullmatch(r"[A-Za-z0-9_]{1,48}", str(key)) and isinstance(value, (int, float, str, bool)):
            if isinstance(value, float) and (value != value or abs(value) == float("inf")):
                continue
            clean_metrics[str(key)] = value
    return {
        "job_id": job_id,
        "status": status,
        "summary": summary,
        "metrics": clean_metrics,
        "received_at": dt.datetime.now(dt.timezone.utc).isoformat(),
    }


def send_telegram(chat_id: int | str | None, message_id: int | None, text: str) -> bool:
    token = os.environ.get("TG_BOT_TOKEN", "").strip()
    if not token or chat_id is None or str(chat_id).strip() == "":
        return False
    payload: dict[str, Any] = {"chat_id": chat_id, "text": text[:4000]}
    if message_id is not None:
        payload["reply_to_message_id"] = message_id
    request = urllib.request.Request(
        f"https://api.telegram.org/bot{token}/sendMessage",
        data=json.dumps(payload, ensure_ascii=False).encode("utf-8"),
        headers={"Content-Type": "application/json"},
        method="POST",
    )
    try:
        with urllib.request.urlopen(request, timeout=20) as response:
            result = json.loads(response.read().decode("utf-8"))
        if result.get("ok") is not True:
            raise RuntimeError("Telegram recusou a notificação.")
        return True
    except urllib.error.HTTPError as exc:
        raise RuntimeError(f"Telegram HTTP {exc.code}.") from None


def main() -> None:
    payload = json.loads(os.environ.get("PAYLOAD_JSON", "{}"))
    if not isinstance(payload, dict):
        raise ValueError("Callback precisa ser um objeto JSON.")
    record = normalize_payload(payload)
    output_dir = Path("outputs")
    output_dir.mkdir(parents=True, exist_ok=True)
    (output_dir / f"{record['job_id']}-kaggle.json").write_text(
        json.dumps(record, ensure_ascii=False, indent=2, allow_nan=False),
        encoding="utf-8",
    )
    lines = [f"[{record['job_id']}] Kaggle status: {record['status']}"]
    if record["summary"]:
        lines.append(record["summary"])
    if record["metrics"]:
        lines.append("Métricas: " + json.dumps(record["metrics"], ensure_ascii=False))
    sent = send_telegram(payload.get("chat_id"), payload.get("message_id"), "\n".join(lines))
    print(json.dumps({"job_id": record["job_id"], "status": record["status"], "telegram_notified": sent}))


if __name__ == "__main__":
    main()
