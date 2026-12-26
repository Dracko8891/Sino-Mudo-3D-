import json
import pathlib
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]


class AgentRouterContractTests(unittest.TestCase):
    def test_router_uses_nvidia_secret_and_never_echoes_http_body(self):
        source = (ROOT / "scripts/router.py").read_text(encoding="utf-8")
        self.assertIn('os.environ.get("NVIDIA_API_KEY"', source)
        self.assertNotIn('os.environ["LLM_API_KEY"]', source)
        self.assertIn("Never echo the URL or response body", source)

    def test_router_writes_gpu_plan_to_isolated_worker_directory(self):
        source = (ROOT / "scripts/router.py").read_text(encoding="utf-8")
        self.assertIn('Path("kaggle_job/tasks") / job_id / "task_plan.json"', source)
        self.assertIn('plan.model_dump()', source)

    def test_worker_metadata_is_private_script_with_gpu_enabled(self):
        path = ROOT / "kaggle_job/kernel-metadata.json"
        metadata = json.loads(path.read_text(encoding="utf-8"))
        self.assertEqual(metadata["kernel_type"], "script")
        self.assertTrue(metadata["is_private"])
        self.assertTrue(metadata["enable_gpu"])
        self.assertTrue((path.parent / metadata["code_file"]).is_file())

    def test_worker_does_not_fake_unimplemented_processing(self):
        source = (ROOT / "kaggle_job/run.py").read_text(encoding="utf-8")
        self.assertIn("Única operação GPU implementada: generate_pbr_materials", source)
        self.assertIn("torch.cuda.is_available()", (ROOT / "kaggle_job/pbr_generator.py").read_text(encoding="utf-8"))
        self.assertNotIn('"sample-1"', source)
        self.assertIn('load_secret("GH_CALLBACK_TOKEN", "GH_CALLBACK_TOKEN")', source)
        self.assertIn('UserSecretsClient().get_secret(secret_name)', source)

    def test_callback_validates_job_id_and_limits_metrics(self):
        source = (ROOT / "scripts/kaggle_callback.py").read_text(encoding="utf-8")
        self.assertIn("safe_job_id", source)
        self.assertIn("clean_metrics", source)
        self.assertNotIn("artifact_url", source)


if __name__ == "__main__":
    unittest.main(verbosity=2)
