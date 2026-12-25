import json
import pathlib
import re
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
GRAPH = json.loads((ROOT / "world" / "initial-wing.json").read_text(encoding="utf-8"))
BLOCKOUT = (ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/World/SinoMudoBlockout.cpp").read_text(encoding="utf-8")
CHARACTER = (ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/Character/SinoMudoCharacter.cpp").read_text(encoding="utf-8")
BUILD_SCRIPT = (ROOT / "Unreal/SinoMudoUE5/Scripts/build_windows.ps1").read_text(encoding="utf-8")


class UnrealBlockoutContractTests(unittest.TestCase):
    def setUp(self):
        self.stair = next(edge for edge in GRAPH["connections"] if edge["id"] == "main_stair")
        self.opening = self.stair["stair"]["opening"]

    def test_stair_count_and_rise_match_world_graph(self):
        count_match = re.search(r"constexpr int32 StepCount = (\d+);", BLOCKOUT)
        self.assertIsNotNone(count_match, "C++ stair count declaration is missing")
        self.assertEqual(int(count_match.group(1)), self.stair["stair"]["riser_count"])
        rise_cm = 500.0 / int(count_match.group(1))
        self.assertAlmostEqual(rise_cm * int(count_match.group(1)), self.stair["stair"]["floor_to_floor"] * 100.0, places=5)

    def test_last_tread_center_matches_architectural_portal(self):
        match = re.search(
            r"const float Y = ([0-9.]+)f - \(\(Index \+ 0\.5f\) \* ([0-9.]+)f\);",
            BLOCKOUT,
        )
        self.assertIsNotNone(match, "Expected explicit linear stair tread placement")
        base_cm, tread_cm = map(float, match.groups())
        count = self.stair["stair"]["riser_count"]
        last_center_cm = base_cm - ((count - 0.5) * tread_cm)
        self.assertAlmostEqual(last_center_cm, self.stair["portal"]["z"] * 100.0, places=4)

        first_center_cm = base_cm - (0.5 * tread_cm)
        half_width_cm = self.stair["stair"]["width"] * 50.0
        x_center_cm = self.stair["portal"]["x"] * 100.0
        arsenal = next(room for room in GRAPH["rooms"] if room["id"] == "arsenal_east")
        self.assertGreaterEqual(x_center_cm - half_width_cm, arsenal["bounds"]["x_min"] * 100.0)
        self.assertLessEqual(x_center_cm + half_width_cm, arsenal["bounds"]["x_max"] * 100.0)
        self.assertGreater(first_center_cm, arsenal["bounds"]["z_min"] * 100.0)
        self.assertLess(first_center_cm, arsenal["bounds"]["z_max"] * 100.0)

    def test_upper_landing_connects_tread_without_closing_stairwell(self):
        match = re.search(
            r"AddFloor\(9\.75f, 13\.05f, (-?[0-9.]+)f, (-?[0-9.]+)f, 5, "
            r'TEXT\("Floor_UpperEastStairLanding"\)\);',
            BLOCKOUT,
        )
        self.assertIsNotNone(match, "Explicit upper stair landing is missing")
        landing_min, landing_max = map(float, match.groups())
        self.assertAlmostEqual(landing_min, self.opening["z_min"], places=4)
        self.assertAlmostEqual(landing_max, self.stair["portal"]["z"] + self.stair["stair"]["tread"] / 2.0, places=4)
        self.assertLess(landing_max, self.opening["z_max"], "Landing must not fill the stairwell void")
        self.assertAlmostEqual(9.75, self.opening["x_min"], places=4)
        self.assertAlmostEqual(13.05, self.opening["x_max"], places=4)

    def test_player_has_visible_non_colliding_proxy_meshes(self):
        for part in ("BodyVisual", "HeadVisual", "LeftArmVisual", "RightArmVisual", "LeftLegVisual", "RightLegVisual"):
            self.assertIn(f'TEXT("{part}")', CHARACTER, f"Missing player proxy component: {part}")
        self.assertIn("ConfigureVisualPart", CHARACTER)
        self.assertIn("ECollisionEnabled::NoCollision", CHARACTER)

    def test_windows_build_script_has_safe_dry_run_and_version_gate(self):
        self.assertIn("[switch]$DryRun", BUILD_SCRIPT)
        self.assertIn("DRY RUN: no build process was started.", BUILD_SCRIPT)
        self.assertIn("$Version.MajorVersion -ne 5 -or $Version.MinorVersion -ne 9", BUILD_SCRIPT)
        self.assertIn("Saved\\BuildLogs", BUILD_SCRIPT)
        self.assertIn("$BuildExitCode = 1", BUILD_SCRIPT)
        self.assertNotIn("-Clean", BUILD_SCRIPT)


if __name__ == "__main__":
    unittest.main(verbosity=2)
