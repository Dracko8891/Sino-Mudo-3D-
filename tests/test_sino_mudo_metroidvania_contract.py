import csv
import json
import pathlib
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
DATA = ROOT / "Unreal/SinoMudoUE5/Content/DataTables/CastleProgression"
SRC = ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo"

class SinoMudoMetroidvaniaContracts(unittest.TestCase):
    def read_csv(self, name):
        with (DATA / name).open(encoding="utf-8-sig", newline="") as stream:
            return list(csv.DictReader(stream))

    def test_campaign_has_31_chapters_in_two_acts(self):
        rows = self.read_csv("DT_SinoMudo_CampaignChapters.csv")
        self.assertEqual(len(rows), 31)
        self.assertEqual([r["ChapterId"] for r in rows], [f"{i:02d}" for i in range(31)])
        self.assertEqual(sum(r["ActId"] == "ACT_I" for r in rows), 19)
        self.assertEqual(sum(r["ActId"] == "ACT_II" for r in rows), 12)
        self.assertEqual(rows[-1]["ChapterId"], "30")
        notes = rows[-1]["DesignNotes"].lower()
        self.assertIn("fase i", notes)
        self.assertIn("fase ii", notes)

    def test_relic_catalog_has_twenty_unique_entries(self):
        rows = self.read_csv("DT_SinoMudo_Relics.csv")
        self.assertEqual(len(rows), 20)
        ids = {r["Id"] for r in rows}
        self.assertEqual(len(ids), 20)
        for token in ("cube_of_zoe", "spirit_orb", "leap_stone", "gravity_boots",
                      "jewel_of_open", "holy_symbol", "merman_statue", "guardian_relic_5", "force_of_echo"):
            self.assertIn(token, ids)

    def test_seven_familiars_and_eight_spells_are_catalogued(self):
        familiars = self.read_csv("DT_SinoMudo_Familiars.csv")
        magic = self.read_csv("DT_SinoMudo_MagicAndWeapons.csv")
        self.assertEqual(len(familiars), 7)
        names = {r["DisplayName"] for r in familiars}
        self.assertIn("Fada Cantora", names)
        self.assertIn("Diabinho Mascarado", names)
        self.assertEqual(sum(r["Category"] == "Spell" for r in magic), 8)

    def test_map_contract_caps_at_200_6(self):
        contract = json.loads((DATA / "SinoMudo_CastleProgression.contract.json").read_text(encoding="utf-8"))
        self.assertEqual(contract["mapCompletion"]["total"], 200.6)
        self.assertEqual(contract["mapCompletion"]["normal"], 100)
        self.assertEqual(contract["mapCompletion"]["inverted"], 100.6)
        self.assertEqual(len(contract["equipmentSlots"]), 7)
        self.assertEqual(len(contract["mapCompletion"]["unlockRequires"]), 2)

    def test_native_form_relic_and_boss_apis(self):
        forms = (SRC / "Forms/SinoMudoFormComponent.h").read_text(encoding="utf-8")
        relics = (SRC / "Relics/SinoMudoRelicSubsystem.h").read_text(encoding="utf-8")
        boss = (SRC / "Bosses/SinoMudoBossBase.h").read_text(encoding="utf-8")
        for token in ("PerformMistGasCloud", "PerformBatFire", "PerformWingSmash", "SetWolfPowerRank"):
            self.assertIn(token, forms)
        for token in ("UnlockRelic", "DiscoverRoom", "GetMapCompletionPercent", "CanEnterInvertedCastle"):
            self.assertIn(token, relics)
        for token in ("ApplyBossDamage", "OnTelegraph", "OnPhaseChanged", "WeakElements", "DropItemIds"):
            self.assertIn(token, boss)

    def test_browser_has_mobile_actions_and_correct_lateral_axis(self):
        html = (ROOT / "prototype/index.html").read_text(encoding="utf-8")
        for token in ('data-a="attack"', 'data-a="interact"', 'data-a="echo"', 'data-a="charge"',
                      'data-a="fire"', 'data-a="gas"', 'data-a="wing"', 'id="mapPercent"',
                      "b=-r/Math.max(1,l)"):
            self.assertIn(token, html)

if __name__ == "__main__":
    unittest.main(verbosity=2)
