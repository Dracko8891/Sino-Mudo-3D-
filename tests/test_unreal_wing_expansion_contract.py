import json
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]


class WingExpansionContractTests(unittest.TestCase):
    def test_expansion_graph_has_resolvable_rooms_gates_puzzles_and_checkpoints(self):
        graph = json.loads((ROOT / "world/wing-expansion-plan.json").read_text(encoding="utf-8"))
        self.assertEqual(graph["status"], "design_contract_not_generated_geometry")
        validated_wings = 0
        for wing in graph["wings"]:
            if not wing.get("rooms"):
                continue  # A named wing stub is a roadmap entry, not a completed graph.
            validated_wings += 1
            rooms = {room["id"] for room in wing["rooms"]}
            gates = {gate["id"] for gate in wing["gates"]}
            puzzles = {puzzle["id"] for puzzle in wing["puzzles"]}
            for edge in wing["connections"]:
                self.assertIn(edge["from"], rooms)
                self.assertIn(edge["to"], rooms)
                if edge["gate"]:
                    self.assertIn(edge["gate"], gates)
            for gate in wing["gates"]:
                self.assertIn(gate["from"], rooms)
                self.assertIn(gate["to"], rooms)
                self.assertIn(gate["required_puzzle"], puzzles)
            for checkpoint in wing["checkpoints"]:
                self.assertIn(checkpoint["room"], rooms)
                self.assertTrue(checkpoint["save_progression"])
        self.assertGreater(validated_wings, 0)

    def test_puzzle_sequences_and_lore_ids_are_unique(self):
        graph = json.loads((ROOT / "world/wing-expansion-plan.json").read_text(encoding="utf-8"))
        validated_wings = 0
        for wing in graph["wings"]:
            if not wing.get("puzzles"):
                continue
            validated_wings += 1
            puzzle_ids = [item["id"] for item in wing["puzzles"]]
            lore_ids = [item["id"] for item in wing["lore_collectibles"]]
            self.assertEqual(len(puzzle_ids), len(set(puzzle_ids)))
            self.assertEqual(len(lore_ids), len(set(lore_ids)))
            for puzzle in wing["puzzles"]:
                self.assertGreaterEqual(len(puzzle["sequence_hz"]), 2)
                self.assertTrue(all(value > 0 for value in puzzle["sequence_hz"]))
        self.assertGreater(validated_wings, 0)


if __name__ == "__main__":
    unittest.main(verbosity=2)
