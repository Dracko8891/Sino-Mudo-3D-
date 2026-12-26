import pathlib
import sys
import unittest
from unittest.mock import patch

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "kaggle_job"))
import run as worker


class KaggleWorkerTests(unittest.TestCase):
    def test_json_fingerprint_processes_items(self):
        results, metrics, status = worker.process_batch(
            {"operation": "json_fingerprint", "items": [{"a": 1}, "x"]},
            deadline=10**20,
        )
        self.assertEqual(status, "completed")
        self.assertEqual(metrics["items_processed"], 2)
        self.assertEqual(len(results[0]["sha256"]), 64)

    def test_unknown_operation_fails_instead_of_claiming_success(self):
        with self.assertRaises(ValueError):
            worker.process_batch({"operation": "arbitrary_code", "items": [1]}, deadline=10**20)

    def test_timeout_returns_partial_result(self):
        results, metrics, status = worker.process_batch(
            {"operation": "json_fingerprint", "items": [1, 2]},
            deadline=0,
        )
        self.assertEqual(status, "partial_timeout")
        self.assertEqual(metrics["items_processed"], 0)
        self.assertEqual(results, [])

    def test_missing_plan_does_not_invent_sample_input(self):
        with patch.object(worker, "__file__", str(ROOT / "kaggle_job" / "run.py")):
            with patch("pathlib.Path.is_file", return_value=False):
                with self.assertRaises(FileNotFoundError):
                    worker.load_plan()


if __name__ == "__main__":
    unittest.main(verbosity=2)
