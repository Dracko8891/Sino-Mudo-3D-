import pathlib
import sys
import unittest
from unittest.mock import patch

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "kaggle_job"))
import run as worker


class KaggleWorkerTests(unittest.TestCase):
    def test_generate_pbr_materials_dispatches_to_generator(self):
        expected_files = [{"material": "basalt_absorptive", "map": "base_color"}]
        expected_metrics = {
            "materials_generated": 1,
            "resolution": 512,
            "output_files": 5,
            "cuda_device": "Test CUDA device",
            "cuda_memory_allocated_bytes": 1024,
            "cuda_max_memory_allocated_bytes": 2048,
        }
        with patch.object(worker, "generate_material_set", return_value=(expected_files, expected_metrics)) as generate:
            results, metrics, status = worker.process_batch(
                {
                    "operation": "generate_pbr_materials",
                    "resolution": 512,
                    "materials": ["basalt_absorptive"],
                    "seed": 42,
                },
                deadline=10**20,
            )
        self.assertEqual(status, "completed")
        self.assertEqual(results, expected_files)
        self.assertEqual(metrics, expected_metrics)
        self.assertEqual(generate.call_args.kwargs["config"]["seed"], 42)

    def test_unsupported_gpu_operation_fails_closed(self):
        with self.assertRaisesRegex(ValueError, "Única operação GPU"):
            worker.process_batch({"operation": "arbitrary_code"}, deadline=10**20)

    def test_invalid_material_is_rejected_before_generation(self):
        with patch.object(worker, "generate_material_set") as generate:
            with self.assertRaisesRegex(ValueError, "Material não registrado"):
                worker.process_batch(
                    {
                        "operation": "generate_pbr_materials",
                        "materials": ["unknown_material"],
                    },
                    deadline=10**20,
                )
            generate.assert_not_called()

    def test_missing_plan_does_not_invent_sample_input(self):
        with patch.object(worker, "__file__", str(ROOT / "kaggle_job" / "run.py")):
            with patch("pathlib.Path.is_file", return_value=False):
                with self.assertRaises(FileNotFoundError):
                    worker.load_plan()


if __name__ == "__main__":
    unittest.main(verbosity=2)
