import subprocess
import unittest
from unittest.mock import patch

from kaggle.sino_mudo_nemotron_lab import run_command


class KaggleCommandSafetyTests(unittest.TestCase):
    def test_timeout_is_returned_as_a_controlled_error(self):
        error = subprocess.TimeoutExpired(cmd=["git", "clone"], timeout=180)
        with patch("kaggle.sino_mudo_nemotron_lab.subprocess.run", side_effect=error):
            result, status = run_command(["git", "clone"], timeout=180)

        self.assertIsNone(result)
        self.assertEqual(status, "timeout")

    def test_missing_executable_is_returned_as_a_controlled_error(self):
        with patch(
            "kaggle.sino_mudo_nemotron_lab.subprocess.run",
            side_effect=FileNotFoundError("git"),
        ):
            result, status = run_command(["git", "clone"])

        self.assertIsNone(result)
        self.assertEqual(status, "command_unavailable")

    def test_success_returns_completed_process(self):
        expected = subprocess.CompletedProcess(["git", "status"], 0, "ok", "")
        with patch(
            "kaggle.sino_mudo_nemotron_lab.subprocess.run",
            return_value=expected,
        ):
            result, status = run_command(["git", "status"])

        self.assertIs(result, expected)
        self.assertIsNone(status)


if __name__ == "__main__":
    unittest.main(verbosity=2)
