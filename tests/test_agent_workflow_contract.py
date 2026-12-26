import pathlib
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]


class AgentWorkflowContractTests(unittest.TestCase):
    def test_dispatch_workflow_isolates_each_task_plan_and_kernel(self):
        source = (ROOT / ".github/workflows/kaggle_dispatch.yml").read_text(encoding="utf-8")
        self.assertIn('RUN_DIR="kaggle_job/runtime/$SLUG"', source)
        self.assertIn('cp "kaggle_job/tasks/$JOB_ID/task_plan.json"', source)
        self.assertIn('KERNEL_ID="damiobruno/sino-mudo-agent-$SLUG"', source)
        self.assertIn('cp kaggle_job/pbr_generator.py "$RUN_DIR/pbr_generator.py"', source)
        self.assertIn('kaggle kernels push -p "$RUN_DIR"', source)
        self.assertIn("kaggle kernels output", source)
        self.assertIn("actions/upload-artifact@v4", source)
        self.assertIn("workflow_call:", source)
        self.assertIn("payload_json:", source)
        self.assertIn('"kernels", "status"', source)
        self.assertNotIn("group: sino-mudo-kaggle-worker", source)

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
