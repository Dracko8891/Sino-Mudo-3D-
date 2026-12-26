import csv
import json
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]
CONTENT = ROOT / "Unreal/SinoMudoUE5/Content/DataTables/EastArsenal"
SOURCE = ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo"


class EastArsenalIntegrationTests(unittest.TestCase):
    def test_east_arsenal_graph_and_gate_order(self):
        graph = json.loads((ROOT / "world/wing-expansion-plan.json").read_text(encoding="utf-8"))
        wing = next(item for item in graph["wings"] if item["id"] == "east_arsenal_wing")
        puzzles = {p["id"]: p for p in wing["puzzles"]}
        gates = {g["id"]: g for g in wing["gates"]}
        self.assertEqual(len(wing["rooms"]), 4)
        self.assertEqual(len(puzzles), 3)
        self.assertEqual(len(wing["checkpoints"]), 2)
        for edge in wing["connections"]:
            if edge["gate"]:
                gate = gates[edge["gate"]]
                self.assertEqual(gate["from"], edge["from"])
                self.assertEqual(gate["to"], edge["to"])
                self.assertEqual(puzzles[gate["required_puzzle"]]["room"], edge["from"])
        cross = next(x for x in graph["inter_wing_connections"] if x["id"] == "gate_foundry_east_arsenal")
        self.assertEqual(cross["from"]["room"], "bell_foundry")
        self.assertEqual(cross["to"]["room"], "east_arsenal_threshold")

    def test_csv_row_schemas_and_unique_ids(self):
        expected = {
            "DT_SinoMudo_EastArsenal_Narrative.csv": ["Name", "Speaker", "Dialogue", "Trigger", "Sequence"],
            "DT_SinoMudo_EastArsenal_MaterialPuzzles.csv": ["Name", "MaterialId", "ResonantFrequencyHz", "FrequencyToleranceHz", "RequiredStrikes", "Transmission", "Hint", "Solution"],
        }
        for filename, fields in expected.items():
            with (CONTENT / filename).open(encoding="utf-8-sig", newline="") as stream:
                reader = csv.DictReader(stream)
                self.assertEqual(reader.fieldnames, fields)
                rows = list(reader)
                self.assertTrue(rows)
                self.assertEqual(len({row["Name"] for row in rows}), len(rows))

    def test_runtime_subsystem_and_ini_paths_are_wired(self):
        header = (SOURCE / "Content/SinoMudoContentSubsystem.h").read_text(encoding="utf-8")
        cpp = (SOURCE / "Content/SinoMudoContentSubsystem.cpp").read_text(encoding="utf-8")
        config = (ROOT / "Unreal/SinoMudoUE5/Config/DefaultGame.ini").read_text(encoding="utf-8")
        self.assertIn("UGameInstanceSubsystem", header)
        self.assertIn("FindRow<FSinoMudoNarrativeRow>", cpp)
        self.assertIn("FindRow<FSinoMudoMaterialPuzzleRow>", cpp)
        self.assertIn("DT_EastArsenal_Narrative", config)
        self.assertIn("DT_EastArsenal_MaterialPuzzles", config)
        self.assertIn("TryLoad()", cpp)

    def test_blockout_has_collision_and_no_tick(self):
        header = (SOURCE / "World/SinoMudoEastArsenalBlockout.h").read_text(encoding="utf-8")
        cpp = (SOURCE / "World/SinoMudoEastArsenalBlockout.cpp").read_text(encoding="utf-8")
        self.assertIn("ASinoMudoEastArsenalBlockout", header)
        self.assertIn("PrimaryActorTick.bCanEverTick = false", cpp)
        self.assertIn("ECollisionEnabled::QueryAndPhysics", cpp)
        for room in ["Threshold", "Catalogue", "ResonanceGallery", "SilentVault"]:
            self.assertIn(room, cpp)
        self.assertIn("East_Gallery_SouthLeft", cpp)
        self.assertIn("East_Gallery_NorthLeft", cpp)

    def test_renderer_budget_is_preserved(self):
        config = (ROOT / "Unreal/SinoMudoUE5/Config/DefaultEngine.ini").read_text(encoding="utf-8")
        self.assertIn("r.DynamicGlobalIlluminationMethod=0", config)
        self.assertIn("r.Shadow.Virtual.Enable=0", config)
        self.assertIn("r.ScreenPercentage=70", config)
        readme = (CONTENT / "README.md").read_text(encoding="utf-8")
        self.assertIn("512 px", readme)
        self.assertIn("packed ORM", readme)


if __name__ == "__main__":
    unittest.main(verbosity=2)
