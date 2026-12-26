import importlib.util
import unittest
from pathlib import Path

SCRIPT = Path(__file__).resolve().parents[1] / "tools" / "asset_gen" / "fetch_cc0_models.py"
SPEC = importlib.util.spec_from_file_location("fetch_cc0_models", SCRIPT)
MODULE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(MODULE)


def make_asset(name="Barrel", project_id="pm-medieval-fair", category="Container",
               public=True, draft=False, url=None):
    return {
        "name": name, "project_id": project_id, "format": "GLB",
        "is_public": public, "is_draft": draft,
        "model_file_url": url or (
            "https://raw.githubusercontent.com/ToxSam/cc0-models-Polygonal-Mind/"
            "main/projects/medieval-fair/Barrel.glb"
        ),
        "metadata": {"attributes": [{"trait_type": "Category", "value": category}]},
    }


class Cc0EnvironmentFetcherTests(unittest.TestCase):
    def test_accepts_allowlisted_cc0_environment_prop(self):
        self.assertTrue(MODULE.is_allowed_asset(make_asset(), {"pm-medieval-fair"}))

    def test_rejects_project_without_cc0_record(self):
        self.assertFalse(MODULE.is_allowed_asset(make_asset(), set()))

    def test_rejects_unknown_name(self):
        self.assertFalse(MODULE.is_allowed_asset(make_asset(name="UnlistedProp"), {"pm-medieval-fair"}))

    def test_rejects_draft_and_private_records(self):
        self.assertFalse(MODULE.is_allowed_asset(make_asset(draft=True), {"pm-medieval-fair"}))
        self.assertFalse(MODULE.is_allowed_asset(make_asset(public=False), {"pm-medieval-fair"}))

    def test_rejects_unapproved_category(self):
        self.assertFalse(MODULE.is_allowed_asset(make_asset(category="Unlisted"), {"pm-medieval-fair"}))

    def test_rejects_external_or_insecure_urls(self):
        self.assertFalse(MODULE.is_allowed_asset(make_asset(url="http://raw.githubusercontent.com/a/b.glb"), {"pm-medieval-fair"}))
        self.assertFalse(MODULE.is_allowed_asset(make_asset(url="https://example.com/model.glb"), {"pm-medieval-fair"}))

    def test_registry_license_controls_selection(self):
        projects = [
            {"id": "pm-medieval-fair", "license": "CC0", "is_public": True},
            {"id": "pm-ca-world", "license": "CC-BY", "is_public": True},
        ]
        ca_world = make_asset(
            name="Bench_01", project_id="pm-ca-world",
            url="https://raw.githubusercontent.com/ToxSam/cc0-models-Polygonal-Mind/main/projects/ca-world/Bench_01.glb",
        )
        selected = MODULE.select_assets(projects, {"pm-medieval-fair": [make_asset()], "pm-ca-world": [ca_world]})
        self.assertEqual([item["name"] for item in selected], ["Barrel"])


if __name__ == "__main__":
    unittest.main()
