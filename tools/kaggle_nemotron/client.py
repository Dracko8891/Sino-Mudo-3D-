"""Small, dependency-free client for NVIDIA's OpenAI-compatible Nemotron endpoint.

Never pass credentials or private project data in prompts. The API key is read
from NVIDIA_API_KEY at runtime and is never included in logs or exceptions.
"""
from __future__ import annotations

import json
import logging
import os
import socket
import time
import urllib.error
import urllib.request
from typing import Any, Callable


BASE_URL = "https://integrate.api.nvidia.com/v1/chat/completions"
MODEL = "nvidia/nemotron-3-ultra-550b-a55b"


class NemotronError(RuntimeError):
    """Base error with messages safe to write to ordinary logs."""


class NemotronAuthenticationError(NemotronError):
    pass


class NemotronHTTPError(NemotronError):
    def __init__(self, status: int):
        self.status = status
        super().__init__(f"NVIDIA endpoint returned HTTP {status}.")


class NemotronResponseError(NemotronError):
    pass


class NemotronClient:
    def __init__(
        self,
        api_key: str | None = None,
        *,
        timeout: float = 60.0,
        max_retries: int = 2,
        backoff_seconds: float = 0.5,
        opener: Callable[..., Any] | None = None,
        sleeper: Callable[[float], None] = time.sleep,
        logger: logging.Logger | None = None,
    ) -> None:
        key = api_key if api_key is not None else os.environ.get("NVIDIA_API_KEY")
        if not key or not key.strip():
            raise NemotronAuthenticationError("NVIDIA_API_KEY is not configured.")
        if timeout <= 0:
            raise ValueError("timeout must be greater than zero")
        if max_retries < 0 or max_retries > 5:
            raise ValueError("max_retries must be between 0 and 5")
        if backoff_seconds < 0:
            raise ValueError("backoff_seconds cannot be negative")

        self._api_key = key.strip()
        self.timeout = timeout
        self.max_retries = max_retries
        self.backoff_seconds = backoff_seconds
        self._opener = opener or urllib.request.urlopen
        self._sleep = sleeper
        self._logger = logger or logging.getLogger("sino_mudo.nemotron")

    def ask(
        self,
        prompt: str,
        *,
        system: str = (
            "You are a senior software engineer. Analyze only the supplied "
            "non-sensitive technical context and distinguish facts from assumptions."
        ),
        max_tokens: int = 2048,
        temperature: float = 0.2,
    ) -> str:
        if not isinstance(prompt, str) or not prompt.strip():
            raise ValueError("prompt must be a non-empty string")
        if not isinstance(system, str) or not system.strip():
            raise ValueError("system must be a non-empty string")
        if not 1 <= max_tokens <= 16384:
            raise ValueError("max_tokens must be between 1 and 16384")
        if not 0 <= temperature <= 2:
            raise ValueError("temperature must be between 0 and 2")

        payload = json.dumps(
            {
                "model": MODEL,
                "messages": [
                    {"role": "system", "content": system},
                    {"role": "user", "content": prompt},
                ],
                "temperature": temperature,
                "max_tokens": max_tokens,
            },
            ensure_ascii=False,
        ).encode("utf-8")
        request = urllib.request.Request(
            BASE_URL,
            data=payload,
            headers={
                "Authorization": f"Bearer {self._api_key}",
                "Content-Type": "application/json",
                "Accept": "application/json",
            },
            method="POST",
        )

        for attempt in range(self.max_retries + 1):
            try:
                with self._opener(request, timeout=self.timeout) as response:
                    raw = response.read()
                return self._extract_content(raw)
            except urllib.error.HTTPError as exc:
                status = int(exc.code)
                retryable = status in (408, 409, 425, 429) or status >= 500
                self._logger.warning("Nemotron HTTP failure: status=%s attempt=%s", status, attempt + 1)
                if retryable and attempt < self.max_retries:
                    self._sleep(self.backoff_seconds * (2 ** attempt))
                    continue
                raise NemotronHTTPError(status) from None
            except (urllib.error.URLError, TimeoutError, socket.timeout, OSError) as exc:
                self._logger.warning(
                    "Nemotron transport failure: type=%s attempt=%s",
                    type(exc).__name__,
                    attempt + 1,
                )
                if attempt < self.max_retries:
                    self._sleep(self.backoff_seconds * (2 ** attempt))
                    continue
                raise NemotronError(
                    f"NVIDIA endpoint unavailable after {attempt + 1} attempt(s): "
                    f"{type(exc).__name__}."
                ) from None

        raise NemotronError("Nemotron request exhausted retry budget.")

    @staticmethod
    def _extract_content(raw: bytes) -> str:
        try:
            data = json.loads(raw.decode("utf-8"))
        except (UnicodeDecodeError, json.JSONDecodeError):
            raise NemotronResponseError("NVIDIA endpoint returned invalid JSON.") from None

        try:
            content = data["choices"][0]["message"]["content"]
        except (KeyError, IndexError, TypeError):
            raise NemotronResponseError("NVIDIA response is missing choices[0].message.content.") from None

        if not isinstance(content, str) or not content.strip():
            raise NemotronResponseError("NVIDIA response content is empty or not text.")
        return content.strip()


def validate_json_report(raw: str) -> dict[str, Any]:
    """Parse a report as a JSON object and reject NaN/Infinity extensions."""
    def reject_constant(value: str) -> None:
        raise ValueError(f"Non-standard JSON numeric constant: {value}")

    try:
        result = json.loads(raw, parse_constant=reject_constant)
    except (json.JSONDecodeError, ValueError):
        raise ValueError("Report is not strict, valid JSON.") from None
    if not isinstance(result, dict):
        raise ValueError("Report root must be a JSON object.")
    return result
