from __future__ import annotations

import os
import unittest
from unittest.mock import patch

from tools.kaggle_nemotron.auto_builder import (
    MAX_FILE_BYTES,
    _extract_json,
    _parse_files,
    _test_environment,
    _validate_path,
)


class NemotronAutoBuilderTests(unittest.TestCase):
    def test_parses_strict_file_response(self):
        payload = _extract_json('{"files":[{"path":"prototype/generated.js","content":"export {};"}]}')
        self.assertEqual(payload["files"][0]["path"], "prototype/generated.js")

    def test_strips_optional_json_fence(self):
        payload = _extract_json('```json\n{"files":[{"path":"prototype/generated.js","content":"ok"}]}\n```')
        self.assertEqual(payload["files"][0]["content"], "ok")

    def test_rejects_path_traversal_and_workflow_changes(self):
        for path in ("prototype/../../.github/workflows/pwn.yml", ".github/workflows/pwn.yml", "/tmp/file.js"):
            with self.subTest(path=path), self.assertRaises(ValueError):
                _validate_path(path)

    def test_rejects_duplicate_paths_and_oversized_files(self):
        with self.assertRaises(ValueError):
            _parse_files({"files": [
                {"path": "prototype/a.js", "content": "a"},
                {"path": "prototype/a.js", "content": "b"},
            ]})
        with self.assertRaises(ValueError):
            _parse_files({"files": [
                {"path": "prototype/large.js", "content": "x" * (MAX_FILE_BYTES + 1)}
            ]})

    def test_test_environment_does_not_receive_secrets_or_github_tokens(self):
        with patch.dict(os.environ, {
            "NVIDIA_API_KEY": "must-not-leak",
            "GITHUB_TOKEN": "must-not-leak",
            "GH_TOKEN": "must-not-leak",
            "KAGGLE_KEY": "must-not-leak",
            "TASK_PROMPT": "private-task",
            "PATH": os.environ.get("PATH", ""),
        }, clear=True):
            env = _test_environment()
        for key in ("NVIDIA_API_KEY", "GITHUB_TOKEN", "GH_TOKEN", "KAGGLE_KEY", "TASK_PROMPT"):
            self.assertNotIn(key, env)
        self.assertIn("PATH", env)


if __name__ == "__main__":
    unittest.main(verbosity=2)
