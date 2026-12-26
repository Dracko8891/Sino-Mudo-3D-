import csv
import json
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]
CONTENT = ROOT / "Unreal/SinoMudoUE5/Content/DataTables/EastArsenal"


class EastArsenalContentContractTests(unittest.TestCase):
    def test_east_arsenal_graph_is_connected_to_foundry(self):
        graph = json.loads((ROOT / "world/wing-expansion-plan.json").read_text(encoding="utf-8"))
        wing = next(item for item in graph["wings"] if item["id"] == "east_arsenal_wing")
        self.assertEqual(wing["entry_gate"], "gate_foundry_east_arsenal")
        self.assertEqual(len(wing["rooms"]), 4)
        self.assertEqual(len(wing["puzzles"]), 3)
        self.assertEqual(len(wing["checkpoints"]), 2)
        self.assertTrue(all(item["save_progression"] for item in wing["checkpoints"]))
        link = next(item for item in graph["inter_wing_connections"] if item["id"] == "gate_foundry_east_arsenal")
        self.assertEqual(link["from"], {"wing": "foundry_wing", "room": "bell_foundry"})
        self.assertEqual(link["to"], {"wing": "east_arsenal_wing", "room": "east_arsenal_threshold"})
        self.assertTrue(link["bidirectional_after_unlock"])
        connections = {item["id"]: item for item in wing["connections"]}
        gates = {item["id"]: item for item in wing["gates"]}
        puzzles = {item["id"]: item for item in wing["puzzles"]}
        for connection in wing["connections"]:
            if connection["gate"]:
                self.assertIn(connection["gate"], gates)
        for gate in wing["gates"]:
            self.assertEqual(puzzles[gate["required_puzzle"]]["room"], gate["from"])

    def test_narrative_csv_matches_unreal_row_struct(self):
        path = CONTENT / "DT_SinoMudo_EastArsenal_Narrative.csv"
        with path.open(encoding="utf-8-sig", newline="") as stream:
            reader = csv.DictReader(stream)
            self.assertEqual(reader.fieldnames, ["Name", "Speaker", "Dialogue", "Trigger", "Sequence"])
            rows = list(reader)
        self.assertEqual(len(rows), 12)
        self.assertEqual(len({row["Name"] for row in rows}), len(rows))
        self.assertTrue(all(row["Speaker"] and row["Dialogue"] and row["Trigger"] for row in rows))
        self.assertEqual([int(row["Sequence"]) for row in rows], list(range(1, 13)))

    def test_material_puzzle_csv_matches_unreal_row_struct(self):
        path = CONTENT / "DT_SinoMudo_EastArsenal_MaterialPuzzles.csv"
        with path.open(encoding="utf-8-sig", newline="") as stream:
            reader = csv.DictReader(stream)
            self.assertEqual(reader.fieldnames, ["Name", "MaterialId", "ResonantFrequencyHz", "FrequencyToleranceHz", "RequiredStrikes", "Transmission", "Hint", "Solution"])
            rows = list(reader)
        self.assertEqual({row["MaterialId"] for row in rows}, {"basalt_absorptive", "slate_conductive", "aged_copper"})
        self.assertEqual(len(rows), 3)
        for row in rows:
            self.assertGreaterEqual(float(row["ResonantFrequencyHz"]), 80)
            self.assertGreaterEqual(float(row["FrequencyToleranceHz"]), 5)
            self.assertGreaterEqual(int(row["RequiredStrikes"]), 1)
            self.assertLessEqual(int(row["RequiredStrikes"]), 8)
            self.assertGreaterEqual(float(row["Transmission"]), 0)
            self.assertLessEqual(float(row["Transmission"]), 1)
            self.assertTrue(row["Hint"] and row["Solution"])

    def test_source_files_do_not_claim_live_ai_or_physical_measurements(self):
        readme = (CONTENT / "README.md").read_text(encoding="utf-8")
        self.assertIn("output from a confirmed Nemotron run", readme)
        self.assertIn("**not** output", readme)
        self.assertIn("fictional gameplay tuning", readme)
        self.assertIn("512 px", readme)
        self.assertIn("no Lumen", readme)
        self.assertIn("no Virtual Shadow Maps", readme)


if __name__ == "__main__":
    unittest.main(verbosity=2)
