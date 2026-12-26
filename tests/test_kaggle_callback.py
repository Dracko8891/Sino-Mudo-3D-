import unittest

from scripts.kaggle_callback import normalize_payload, safe_job_id


class KaggleCallbackTests(unittest.TestCase):
    def test_rejects_path_traversal_job_id(self):
        with self.assertRaises(ValueError):
            safe_job_id("../../outside")

    def test_normalizes_status_and_drops_nested_metrics(self):
        record = normalize_payload({
            "job_id": "20261226T120000_123456",
            "status": "running",
            "summary": "ok",
            "metrics": {"count": 4, "nested": {"secret": "x"}, "nan": float("nan")},
        })
        self.assertEqual(record["status"], "unknown")
        self.assertEqual(record["metrics"], {"count": 4})

    def test_accepts_known_terminal_status(self):
        record = normalize_payload({
            "job_id": "20261226T120000_123456",
            "status": "completed",
        })
        self.assertEqual(record["status"], "completed")


if __name__ == "__main__":
    unittest.main(verbosity=2)
