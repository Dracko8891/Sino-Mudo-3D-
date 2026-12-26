from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.kaggle_nemotron.generate_content import validate_content_payload


class NemotronContentTests(unittest.TestCase):
    def payload(self):
        return {
            "narrative": [{
                "Name": f"LORE_{i:03d}", "Speaker": "Eco", "Dialogue": "A pedra guarda o som.",
                "Trigger": "echo_pulse", "Sequence": i
            } for i in range(1, 7)],
            "puzzles": [
                {"Name": "PUZZLE_BASALT", "MaterialId": "basalt_absorptive", "ResonantFrequencyHz": 220,
                 "FrequencyToleranceHz": 30, "RequiredStrikes": 2, "Transmission": 0.18, "Hint": "Ouça.", "Solution": "Absorva."},
                {"Name": "PUZZLE_SLATE", "MaterialId": "slate_conductive", "ResonantFrequencyHz": 440,
                 "FrequencyToleranceHz": 25, "RequiredStrikes": 1, "Transmission": 0.88, "Hint": "Siga.", "Solution": "Conduza."},
                {"Name": "PUZZLE_COPPER", "MaterialId": "aged_copper", "ResonantFrequencyHz": 660,
                 "FrequencyToleranceHz": 20, "RequiredStrikes": 3, "Transmission": 0.94, "Hint": "Espere.", "Solution": "Ressoar."}
            ]
        }

    def test_accepts_three_materials_and_datatable_rows(self):
        data = validate_content_payload(self.payload())
        self.assertEqual(len(data["narrative"]), 6)
        self.assertEqual({row["MaterialId"] for row in data["puzzles"]},
                         {"basalt_absorptive", "slate_conductive", "aged_copper"})

    def test_rejects_duplicate_material_profiles(self):
        data = self.payload()
        data["puzzles"][2]["MaterialId"] = "slate_conductive"
        with self.assertRaises(ValueError):
            validate_content_payload(data)

    def test_rejects_out_of_range_gameplay_parameters(self):
        data = self.payload()
        data["puzzles"][0]["ResonantFrequencyHz"] = 50000
        with self.assertRaises(ValueError):
            validate_content_payload(data)


if __name__ == "__main__":
    unittest.main(verbosity=2)
