from __future__ import annotations

import hmac
import json
import os
import re
import urllib.error
import urllib.request
from http.server import BaseHTTPRequestHandler
from typing import Any


MAX_BODY_BYTES = 1_000_000
MAX_COMMAND_CHARS = 3_500


def _json_response(handler: BaseHTTPRequestHandler, status: int, payload: dict[str, Any]) -> None:
    body = json.dumps(payload, ensure_ascii=False).encode("utf-8")
    handler.send_response(status)
    handler.send_header("Content-Type", "application/json; charset=utf-8")
    handler.send_header("Content-Length", str(len(body)))
    handler.send_header("Cache-Control", "no-store")
    handler.end_headers()
    handler.wfile.write(body)


def _allowed_chat(chat_id: Any) -> bool:
    configured = {
        item.strip()
        for item in os.environ.get("TG_ALLOWED_CHAT_IDS", "").split(",")
        if item.strip()
    }
    return bool(configured) and str(chat_id) in configured


def _dispatch_telegram_update(update: dict[str, Any]) -> tuple[int, dict[str, Any]]:
    message = update.get("message") or update.get("edited_message")
    if not isinstance(message, dict):
        return 200, {"ok": True, "ignored": "no_message"}

    sender = message.get("from") or {}
    if not isinstance(sender, dict) or sender.get("is_bot") is True:
        return 200, {"ok": True, "ignored": "bot_message"}

    chat = message.get("chat") or {}
    chat_id = chat.get("id") if isinstance(chat, dict) else None
    if chat_id is None or not _allowed_chat(chat_id):
        return 403, {"ok": False, "error": "chat_not_allowed"}

    command = message.get("text")
    if not isinstance(command, str):
        return 200, {"ok": True, "ignored": "non_text_message"}
    command = command.strip()
    if not command:
        return 200, {"ok": True, "ignored": "empty_message"}
    if len(command) > MAX_COMMAND_CHARS:
        return 413, {"ok": False, "error": "message_too_large"}

    repository = os.environ.get("GITHUB_REPOSITORY", "").strip()
    token = os.environ.get("GH_DISPATCH_TOKEN", "").strip()
    if not re.fullmatch(r"[A-Za-z0-9_.-]+/[A-Za-z0-9_.-]+", repository):
        return 500, {"ok": False, "error": "server_repository_not_configured"}
    if not token:
        return 500, {"ok": False, "error": "server_dispatch_token_not_configured"}

    payload = {
        "event_type": "telegram-command",
        "client_payload": {
            "command": command,
            "chat_id": chat_id,
            "message_id": message.get("message_id"),
            "user_id": sender.get("id"),
            "mode": "auto",
            "source": "telegram",
        },
    }
    request = urllib.request.Request(
        f"https://api.github.com/repos/{repository}/dispatches",
        data=json.dumps(payload, ensure_ascii=False).encode("utf-8"),
        headers={
            "Authorization": f"Bearer {token}",
            "Accept": "application/vnd.github+json",
            "X-GitHub-Api-Version": "2022-11-28",
            "Content-Type": "application/json",
            "User-Agent": "sino-mudo-telegram-webhook",
        },
        method="POST",
    )
    try:
        with urllib.request.urlopen(request, timeout=15) as response:
            if response.status not in (200, 201, 202, 204):
                return 502, {"ok": False, "error": "github_dispatch_rejected"}
    except urllib.error.HTTPError as exc:
        # Do not return GitHub's response body: it may contain operational details.
        return (502 if exc.code >= 500 else 502), {
            "ok": False,
            "error": "github_dispatch_failed",
            "upstream_status": exc.code,
        }
    except (urllib.error.URLError, TimeoutError):
        return 502, {"ok": False, "error": "github_dispatch_unreachable"}

    return 200, {"ok": True, "dispatched": True}


class handler(BaseHTTPRequestHandler):
    """Vercel Python serverless handler for Telegram webhook updates."""

    def do_POST(self) -> None:
        expected_secret = os.environ.get("TELEGRAM_WEBHOOK_SECRET", "").strip()
        supplied_secret = self.headers.get("X-Telegram-Bot-Api-Secret-Token", "")
        if not expected_secret or not hmac.compare_digest(supplied_secret, expected_secret):
            _json_response(self, 401, {"ok": False, "error": "unauthorized"})
            return

        try:
            length = int(self.headers.get("Content-Length", "0"))
        except ValueError:
            _json_response(self, 400, {"ok": False, "error": "invalid_content_length"})
            return
        if length <= 0 or length > MAX_BODY_BYTES:
            _json_response(self, 413, {"ok": False, "error": "invalid_body_size"})
            return

        try:
            raw = self.rfile.read(length)
            update = json.loads(raw.decode("utf-8"))
            if not isinstance(update, dict):
                raise ValueError("payload_not_object")
        except (UnicodeDecodeError, json.JSONDecodeError, ValueError):
            _json_response(self, 400, {"ok": False, "error": "invalid_json"})
            return

        status, payload = _dispatch_telegram_update(update)
        _json_response(self, status, payload)

    def do_GET(self) -> None:
        _json_response(self, 200, {"ok": True, "service": "sino-mudo-telegram-webhook"})

    def log_message(self, format: str, *args: Any) -> None:
        # Avoid logging message contents, query strings or credentials.
        return
