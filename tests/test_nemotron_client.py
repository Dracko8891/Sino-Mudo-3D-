import io
import json
import logging
import os
import urllib.error
import unittest
from unittest.mock import Mock, patch

from tools.kaggle_nemotron.client import (
    NemotronAuthenticationError,
    NemotronClient,
    NemotronError,
    NemotronHTTPError,
    NemotronResponseError,
    validate_json_report,
)


def response_for(payload):
    return io.BytesIO(json.dumps(payload).encode("utf-8"))


class NemotronClientTests(unittest.TestCase):
    def test_missing_api_key_fails_without_network_access(self):
        with patch.dict(os.environ, {}, clear=True):
            with self.assertRaises(NemotronAuthenticationError):
                NemotronClient()

    def test_successful_response_and_auth_header(self):
        opener = Mock(return_value=response_for({
            "choices": [{"message": {"content": "NEMOTRON_CONNECTION_OK"}}]
        }))
        client = NemotronClient(api_key="unit-test-secret", opener=opener)
        result = client.ask("Return a connectivity marker.", max_tokens=32)

        self.assertEqual(result, "NEMOTRON_CONNECTION_OK")
        request = opener.call_args.args[0]
        self.assertEqual(request.get_header("Authorization"), "Bearer unit-test-secret")
        self.assertEqual(opener.call_args.kwargs["timeout"], 60.0)

    def test_empty_response_content_is_rejected(self):
        opener = Mock(return_value=response_for({
            "choices": [{"message": {"content": "  "}}]
        }))
        client = NemotronClient(api_key="test", opener=opener, max_retries=0)
        with self.assertRaises(NemotronResponseError):
            client.ask("test")

    def test_missing_response_shape_is_rejected(self):
        opener = Mock(return_value=response_for({"choices": []}))
        client = NemotronClient(api_key="test", opener=opener, max_retries=0)
        with self.assertRaises(NemotronResponseError):
            client.ask("test")

    def test_non_retryable_http_error_is_reported_without_body(self):
        error = urllib.error.HTTPError(
            "https://example.invalid", 400, "bad request", None, io.BytesIO(b"secret echo")
        )
        opener = Mock(side_effect=error)
        client = NemotronClient(api_key="test-secret", opener=opener, max_retries=3, sleeper=lambda _: None)
        with self.assertRaises(NemotronHTTPError) as caught:
            client.ask("test")
        self.assertEqual(caught.exception.status, 400)
        self.assertEqual(opener.call_count, 1)
        self.assertNotIn("secret", str(caught.exception))

    def test_transient_http_error_retries_then_succeeds(self):
        error = urllib.error.HTTPError(
            "https://example.invalid", 503, "unavailable", None, io.BytesIO(b"ignored")
        )
        opener = Mock(side_effect=[
            error,
            response_for({"choices": [{"message": {"content": "recovered"}}]}),
        ])
        client = NemotronClient(
            api_key="test", opener=opener, max_retries=1,
            backoff_seconds=0, sleeper=lambda _: None
        )
        self.assertEqual(client.ask("test"), "recovered")
        self.assertEqual(opener.call_count, 2)

    def test_timeout_retries_and_does_not_leak_secret_to_logs(self):
        stream = io.StringIO()
        logger = logging.getLogger("test.nemotron.secret")
        logger.handlers.clear()
        logger.propagate = False
        logger.setLevel(logging.WARNING)
        logger.addHandler(logging.StreamHandler(stream))
        opener = Mock(side_effect=TimeoutError("test-secret"))
        client = NemotronClient(
            api_key="test-secret", opener=opener, max_retries=1,
            backoff_seconds=0, sleeper=lambda _: None, logger=logger
        )
        with self.assertRaises(NemotronError) as caught:
            client.ask("test")
        self.assertEqual(opener.call_count, 2)
        self.assertNotIn("test-secret", str(caught.exception))
        self.assertNotIn("test-secret", stream.getvalue())

    def test_json_report_validation(self):
        self.assertEqual(validate_json_report('{"status":"ok","checks":[]}')["status"], "ok")
        with self.assertRaises(ValueError):
            validate_json_report("[1, 2]")
        with self.assertRaises(ValueError):
            validate_json_report('{"score":NaN}')


if __name__ == "__main__":
    unittest.main(verbosity=2)
