import io
import json
import unittest
import urllib.error
from unittest.mock import Mock

from tools.kaggle_nemotron.live_check import ENDPOINT, MARKER, MODEL, run_check


class FakeResponse:
    def __init__(self, payload, status=200):
        self._payload = payload
        self.status = status

    def __enter__(self):
        return self

    def __exit__(self, exc_type, exc, tb):
        return False

    def read(self):
        return json.dumps(self._payload).encode("utf-8")


class NemotronLiveCheckTests(unittest.TestCase):
    def test_success_records_endpoint_model_latency_and_response(self):
        opener = Mock(return_value=FakeResponse({
            "choices": [{"message": {"content": MARKER}}]
        }))
        result = run_check("mock-secret", opener=opener)
        self.assertEqual(result["status"], "connected")
        self.assertEqual(result["http_status"], 200)
        self.assertTrue(result["marker_valid"])
        self.assertEqual(result["response_text"], MARKER)
        self.assertGreaterEqual(result["latency_ms"], 0)
        request = opener.call_args.args[0]
        self.assertEqual(request.full_url, ENDPOINT)
        self.assertEqual(json.loads(request.data)["model"], MODEL)
        self.assertEqual(request.get_header("Authorization"), "Bearer mock-secret")

    def test_http_error_records_status_without_body_or_secret(self):
        error = urllib.error.HTTPError(
            "https://example.invalid", 401, "unauthorized", None,
            io.BytesIO(b"mock-secret must not be logged")
        )
        result = run_check("mock-secret", opener=Mock(side_effect=error))
        self.assertEqual(result["status"], "failed")
        self.assertEqual(result["http_status"], 401)
        self.assertEqual(result["error_type"], "HTTPError")
        self.assertNotIn("mock-secret", json.dumps(result))

    def test_timeout_is_recorded_without_secret(self):
        result = run_check("mock-secret", opener=Mock(side_effect=TimeoutError("mock-secret")))
        self.assertEqual(result["status"], "failed")
        self.assertIsNone(result["http_status"])
        self.assertEqual(result["error_type"], "TimeoutError")
        self.assertNotIn("mock-secret", json.dumps(result))

    def test_missing_key_fails_before_network(self):
        opener = Mock()
        with self.assertRaises(RuntimeError):
            run_check(None, opener=opener)
        opener.assert_not_called()


if __name__ == "__main__":
    unittest.main(verbosity=2)
