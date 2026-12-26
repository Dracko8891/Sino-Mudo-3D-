import csv
import json
import pathlib
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
DATA_DIR = ROOT / "Unreal/SinoMudoUE5/Content/DataTables/CastleProgression"
CSV_PATH = DATA_DIR / "DT_SinoMudo_CampaignChapters.csv"
CONTRACT_PATH = DATA_DIR / "DT_SinoMudo_CampaignChapters.contract.json"


class SinoMudoCampaignContracts(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.contract = json.loads(CONTRACT_PATH.read_text(encoding="utf-8"))
        with CSV_PATH.open(encoding="utf-8-sig", newline="") as handle:
            cls.rows = list(csv.DictReader(handle))

    def test_contract_declares_unreal_datatable_and_inclusive_count(self):
        self.assertEqual(self.contract["dataTable"], "DT_SinoMudo_CampaignChapters")
        self.assertEqual(self.contract["engineCompatibility"], "Unreal Engine 5.9")
        self.assertEqual(self.contract["counting"]["expectedRows"], 31)
        self.assertEqual(self.contract["counting"]["actI"]["rows"], 19)
        self.assertEqual(self.contract["counting"]["actII"]["rows"], 12)
        self.assertIn("SecondaryUnlockIds", self.contract["recordSchema"]["required"])
        self.assertEqual(len(self.contract["columns"]), 16)
        self.assertEqual(self.contract["recordSchema"]["properties"]["IsOptional"]["type"], "boolean")

    def test_chapter_ids_are_contiguous_and_zero_padded(self):
        self.assertEqual([row["ChapterId"] for row in self.rows],
                         [f"{i:02d}" for i in range(31)])

    def test_act_and_map_layer_boundaries(self):
        for row in self.rows[:19]:
            self.assertEqual(row["ActId"], "ACT_I")
            self.assertEqual(row["MapLayer"], "NORMAL")
        for row in self.rows[19:]:
            self.assertEqual(row["ActId"], "ACT_II")
            self.assertEqual(row["MapLayer"], "INVERTED")

    def test_every_chapter_has_zone_boss_and_access_requirement(self):
        for row in self.rows:
            for field in ("Title", "ZoneId", "ZoneName", "BossId", "BossName",
                          "UnlockType", "AccessRequirement"):
                self.assertTrue(row[field].strip(), f"{row['ChapterId']} missing {field}")

    def test_five_distinct_shadow_relic_guardians_exist(self):
        relics = [row for row in self.rows if row["UnlockType"] == "SHADOW_RELIC"]
        self.assertEqual(len(relics), 5)
        self.assertEqual([row["ChapterId"] for row in relics], ["19", "21", "23", "25", "27"])
        self.assertEqual(len({row["UnlockId"] for row in relics}), 5)

    def test_seven_familiars_and_rare_variants_are_represented(self):
        familiar_rows = [row for row in self.rows if row["UnlockType"] == "FAMILIAR"]
        expected = {
            "FAM_FAERIE_GUIDE", "FAM_FAERIE_SINGER", "FAM_INCUBUS",
            "FAM_MASKED_IMP", "FAM_AUTONOMOUS_SWORD", "FAM_ECHO_BAT",
            "FAM_DRAINING_WRAITH",
        }
        all_ids = {row["UnlockId"] for row in familiar_rows}
        for row in self.rows:
            all_ids.update(filter(None, row.get("SecondaryUnlockIds", "").split("|")))
        self.assertEqual(all_ids, expected)
        self.assertIn("FAM_FAERIE_GUIDE", all_ids)
        self.assertIn("FAM_FAERIE_SINGER", all_ids)
        self.assertIn("FAM_MASKED_IMP", all_ids)

    def test_optional_boss_does_not_gate_final_chapter(self):
        optional = next(row for row in self.rows if row["ChapterId"] == "29")
        final = next(row for row in self.rows if row["ChapterId"] == "30")
        self.assertEqual(optional["IsOptional"].lower(), "true")
        self.assertEqual(final["IsOptional"].lower(), "false")
        self.assertNotIn("capítulo 29", final["AccessRequirement"].lower())

    def test_mobile_controls_and_corrected_lateral_axis_remain_present(self):
        html = (ROOT / "prototype/index.html").read_text(encoding="utf-8")
        self.assertIn('const a=f/Math.max(1,l),b=-r/Math.max(1,l)', html)
        self.assertIn('id="mobile"', html)
        self.assertIn('id="stick"', html)
        for control in ('data-a="jump"', 'data-a="wolf"', 'data-a="mist"',
                        'data-a="bat"', 'data-a="menu"'):
            self.assertIn(control, html)


if __name__ == "__main__":
    unittest.main(verbosity=2)
