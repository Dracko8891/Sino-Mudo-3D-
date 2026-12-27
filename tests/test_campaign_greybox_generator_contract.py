import json
import pathlib
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
MANIFEST = ROOT / "world/campaign-zone-manifest.json"
GENERATOR = ROOT / "Unreal/SinoMudoUE5/Scripts/generate_campaign_greybox.py"

class CampaignGreyboxGeneratorContract(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
        cls.source = GENERATOR.read_text(encoding="utf-8")

    def test_all_campaign_zones_have_unique_map_asset_paths(self):
        paths = [zone["mapAsset"] for zone in self.manifest["zones"]]
        self.assertEqual(len(paths), 31)
        self.assertEqual(len(paths), len(set(paths)))
        self.assertTrue(all(path.startswith("/Game/Maps/Campaign/") for path in paths))

    def test_generator_is_non_destructive_and_saves_each_map(self):
        self.assertIn("does_asset_exist(asset_path)", self.source)
        self.assertIn("Skipping existing map; no overwrite", self.source)
        self.assertIn("new_level(asset_path)", self.source)
        self.assertIn("save_current_level()", self.source)
        self.assertIn('build_corridor(cube_mesh, zone, index, zone["rooms"],', self.source)

    def test_generator_uses_room_roles_and_boss_phase_data(self):
        self.assertIn("room[\"role\"] == \"mechanism\"", self.source)
        self.assertIn("room[\"role\"] == \"boss_arena\"", self.source)
        self.assertIn("boss_id", self.source)
        self.assertIn("encounter_table", self.source)
        self.assertIn("boss_arena", self.source)

    def test_geometry_claims_remain_separate_from_manifest_design_status(self):
        self.assertTrue(all(zone["geometryStatus"] == "not_generated" for zone in self.manifest["zones"]))
        self.assertIn("visual blockout only, not gravity simulation", self.source)
        self.assertIn("room shells only, not fluid simulation", self.source)

if __name__ == "__main__":
    unittest.main(verbosity=2)
