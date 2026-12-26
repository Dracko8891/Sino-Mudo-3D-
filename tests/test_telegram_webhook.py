from __future__ import annotations

import json
import os
import unittest
from unittest.mock import patch

from api import telegram_webhook


class FakeResponse:
    status = 204

    def __enter__(self):
        return self

    def __exit__(self, *_args):
        return False


class TelegramWebhookTests(unittest.TestCase):
    def setUp(self):
        self.env = patch.dict(os.environ, {
            "GITHUB_REPOSITORY": "Dracko8891/Sino-Mudo-3D-",
            "GH_DISPATCH_TOKEN": "test-token-not-real",
            "TG_ALLOWED_CHAT_IDS": "123456",
        }, clear=False)
        self.env.start()
        self.addCleanup(self.env.stop)

    def _update(self, text="analyze castle graph"):
        return {
            "message": {
                "message_id": 77,
                "text": text,
                "chat": {"id": 123456},
                "from": {"id": 987, "is_bot": False},
            }
        }

    @patch("api.telegram_webhook.urllib.request.urlopen", return_value=FakeResponse())
    def test_allowed_text_dispatches_expected_event(self, mocked_urlopen):
        status, body = telegram_webhook._dispatch_telegram_update(self._update())
        self.assertEqual(status, 200)
        self.assertTrue(body["dispatched"])
        request = mocked_urlopen.call_args.args[0]
        self.assertTrue(request.full_url.endswith("/repos/Dracko8891/Sino-Mudo-3D-/dispatches"))
        payload = json.loads(request.data.decode("utf-8"))
        self.assertEqual(payload["event_type"], "telegram-command")
        self.assertEqual(payload["client_payload"]["command"], "analyze castle graph")
        self.assertEqual(payload["client_payload"]["chat_id"], 123456)

    def test_unknown_chat_is_rejected(self):
        update = self._update()
        update["message"]["chat"]["id"] = 555
        status, body = telegram_webhook._dispatch_telegram_update(update)
        self.assertEqual(status, 403)
        self.assertEqual(body["error"], "chat_not_allowed")

    def test_empty_allowlist_fails_closed(self):
        with patch.dict(os.environ, {"TG_ALLOWED_CHAT_IDS": ""}):
            status, _ = telegram_webhook._dispatch_telegram_update(self._update())
        self.assertEqual(status, 403)

    def test_non_text_update_is_ignored(self):
        update = self._update()
        update["message"].pop("text")
        status, body = telegram_webhook._dispatch_telegram_update(update)
        self.assertEqual(status, 200)
        self.assertEqual(body["ignored"], "non_text_message")

    def test_oversized_message_is_rejected(self):
        status, body = telegram_webhook._dispatch_telegram_update(
            self._update("x" * (telegram_webhook.MAX_COMMAND_CHARS + 1))
        )
        self.assertEqual(status, 413)
        self.assertEqual(body["error"], "message_too_large")


if __name__ == "__main__":
    unittest.main()
