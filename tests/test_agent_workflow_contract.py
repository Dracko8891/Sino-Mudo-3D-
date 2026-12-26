import pathlib
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]


class AgentWorkflowContractTests(unittest.TestCase):
    def test_dispatch_workflow_serializes_shared_kernel_and_plan(self):
        source = (ROOT / ".github/workflows/kaggle_dispatch.yml").read_text(encoding="utf-8")
        self.assertIn("group: sino-mudo-kaggle-worker", source)
        self.assertIn("cancel-in-progress: false", source)
        self.assertIn("kaggle kernels push -p kaggle_job", source)
        self.assertIn("kaggle kernels status", source)

    def test_callback_workflow_has_bounded_push_retries_without_swallowing_failure(self):
        source = (ROOT / ".github/workflows/kaggle_callback.yml").read_text(encoding="utf-8")
        self.assertIn('git fetch origin "$TARGET_REF"', source)
        self.assertIn('git rebase "origin/$TARGET_REF"', source)
        self.assertIn('git push origin "HEAD:$TARGET_REF"', source)
        self.assertNotIn("|| true", source)

    def test_workflows_are_explicit_about_default_branch_event(self):
        dispatch = (ROOT / ".github/workflows/kaggle_dispatch.yml").read_text(encoding="utf-8")
        callback = (ROOT / ".github/workflows/kaggle_callback.yml").read_text(encoding="utf-8")
        self.assertIn("repository_dispatch:", dispatch)
        self.assertIn("repository_dispatch:", callback)


if __name__ == "__main__":
    unittest.main(verbosity=2)
