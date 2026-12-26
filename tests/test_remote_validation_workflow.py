from pathlib import Path
import unittest


ROOT = Path(__file__).resolve().parents[1]
WORKFLOW = ROOT / ".github" / "workflows" / "remote_validation.yml"


class RemoteValidationWorkflowTests(unittest.TestCase):
    def test_report_push_rebases_over_concurrent_branch_updates(self):
        source = WORKFLOW.read_text(encoding="utf-8")
        self.assertIn('git fetch origin "${GITHUB_REF_NAME}"', source)
        self.assertIn('git rebase "origin/${GITHUB_REF_NAME}"', source)
        self.assertIn('git push origin "HEAD:${GITHUB_REF_NAME}"', source)


if __name__ == "__main__":
    unittest.main(verbosity=2)
