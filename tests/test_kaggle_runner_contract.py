import json
import pathlib
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
KAGGLE_DIR = ROOT / "kaggle"


class KaggleRunnerContractTests(unittest.TestCase):
    def test_kernel_metadata_is_valid_and_points_to_existing_source(self):
        metadata_path = KAGGLE_DIR / "kernel-metadata.json"
        metadata = json.loads(metadata_path.read_text(encoding="utf-8"))

        self.assertEqual(metadata["id"], "damiobruno/sino-mudo-nemotron-lab")
        self.assertEqual(metadata["language"], "python")
        self.assertEqual(metadata["kernel_type"], "notebook")
        self.assertTrue(metadata["is_private"])
        self.assertFalse(metadata["enable_gpu"])
        self.assertTrue(metadata["enable_internet"])
        self.assertEqual(metadata["dataset_sources"], [])
        self.assertEqual(metadata["competition_sources"], [])
        self.assertEqual(metadata["kernel_sources"], [])
        self.assertTrue((KAGGLE_DIR / metadata["code_file"]).is_file())

    def test_kaggle_runner_has_valid_python_syntax(self):
        source = (KAGGLE_DIR / "sino_mudo_nemotron_lab.py").read_text(encoding="utf-8")
        compile(source, "sino_mudo_nemotron_lab.py", "exec")

    def test_runner_does_not_embed_api_credentials(self):
        source = (KAGGLE_DIR / "sino_mudo_nemotron_lab.py").read_text(encoding="utf-8")
        self.assertIn('get_secret("NVIDIA_API_KEY")', source)
        self.assertNotIn("Bearer ", source)
        self.assertNotIn("NVIDIA_API_KEY=", source)


if __name__ == "__main__":
    unittest.main(verbosity=2)
