from pathlib import Path
import unittest


ROOT = Path(__file__).resolve().parents[1]
WORKFLOW = ROOT / ".github" / "workflows" / "remote_validation.yml"


class RemoteValidationWorkflowTests(unittest.TestCase):
    def test_report_push_targets_the_requested_branch_and_rebases_updates(self):
        source = WORKFLOW.read_text(encoding="utf-8")
        self.assertIn("target_ref:", source)
        self.assertIn("ref: ${{ inputs.target_ref || github.ref_name }}", source)
        self.assertIn('git fetch origin "$TARGET_REF"', source)
        self.assertIn('git rebase "origin/$TARGET_REF"', source)
        self.assertIn('git push origin "HEAD:$TARGET_REF"', source)


if __name__ == "__main__":
    unittest.main(verbosity=2)
