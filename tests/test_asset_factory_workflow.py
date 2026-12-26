from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]


class AssetFactoryWorkflowTests(unittest.TestCase):
    def test_factory_dispatches_nemotron_and_kaggle_gpu(self):
        workflow = (ROOT / ".github/workflows/assets_factory.yml").read_text(encoding="utf-8")
        generator = (ROOT / "tools/kaggle_nemotron/generate_content.py").read_text(encoding="utf-8")
        self.assertIn("workflow_dispatch:", workflow)
        self.assertIn("enable_gpu\": True", workflow)
        self.assertIn("kaggle kernels push", workflow)
        self.assertIn("DT_SinoMudo_Narrative.json", generator)
        self.assertIn("nvidia/nemotron-3-ultra-550b-a55b", generator)
        self.assertIn("Generate 18 PBR maps on Kaggle GPU", workflow)


if __name__ == "__main__":
    unittest.main(verbosity=2)
