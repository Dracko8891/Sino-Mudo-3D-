import csv
import json
import pathlib
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
DATA = ROOT / "Unreal/SinoMudoUE5/Content/DataTables/CastleProgression"
CHAPTERS = DATA / "DT_SinoMudo_CampaignChapters.csv"
BOSSES = DATA / "DT_SinoMudo_BossPhases.csv"
LEVELS = ROOT / "world/campaign-zone-manifest.json"
BOSS_HEADER = ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/Bosses/SinoMudoBossPhaseRow.h"
BOSS_BASE_H = ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/Bosses/SinoMudoBossBase.h"
BOSS_BASE_CPP = ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/Bosses/SinoMudoBossBase.cpp"
IMPORTER = ROOT / "Unreal/SinoMudoUE5/Scripts/import_boss_phase_datatable.py"


def read_csv(path):
    with path.open(encoding="utf-8-sig", newline="") as handle:
        return list(csv.DictReader(handle))


class CampaignBossAndLevelContracts(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.chapters = read_csv(CHAPTERS)
        cls.boss_phases = read_csv(BOSSES)
        cls.levels = json.loads(LEVELS.read_text(encoding="utf-8"))

    def test_every_campaign_boss_has_two_data_driven_phases(self):
        expected = {row["BossId"] for row in self.chapters}
        grouped = {}
        for row in self.boss_phases:
            grouped.setdefault(row["BossId"], []).append(row)
        self.assertEqual(set(grouped), expected)
        for boss_id, phases in grouped.items():
            phases.sort(key=lambda row: int(row["PhaseIndex"]))
            self.assertEqual([int(row["PhaseIndex"]) for row in phases], [1, 2], boss_id)
            self.assertAlmostEqual(float(phases[0]["HealthThreshold"]), 0.66, places=4)
            self.assertAlmostEqual(float(phases[1]["HealthThreshold"]), 0.33, places=4)
            for phase in phases:
                self.assertGreater(float(phase["TelegraphSeconds"]), 0.0)
                self.assertTrue(phase["AttackId"].strip())
                self.assertTrue(phase["AttackDescription"].strip())

    def test_boss_phase_rows_have_unique_keys_and_valid_references(self):
        keys = [row["Name"] for row in self.boss_phases]
        self.assertEqual(len(keys), len(set(keys)))
        self.assertEqual(len(self.boss_phases), len(self.chapters) * 2)
        chapter_by_boss = {row["BossId"]: row for row in self.chapters}
        for row in self.boss_phases:
            chapter = chapter_by_boss[row["BossId"]]
            self.assertEqual(row["ChapterId"], chapter["ChapterId"])
            self.assertEqual(row["BossName"], chapter["BossName"])
            self.assertGreater(float(row["BossMaxHealth"]), 0.0)

    def test_every_chapter_has_a_connected_level_flow_and_boss_arena(self):
        zones = self.levels["zones"]
        self.assertEqual(len(zones), len(self.chapters))
        by_chapter = {zone["chapterId"]: zone for zone in zones}
        for chapter in self.chapters:
            zone = by_chapter[chapter["ChapterId"]]
            self.assertEqual(zone["zoneId"], chapter["ZoneId"])
            self.assertEqual(zone["bossId"], chapter["BossId"])
            self.assertEqual(zone["mapLayer"], chapter["MapLayer"])
            self.assertEqual(zone["layoutStatus"], "design_contract_only")
            rooms = {room["id"]: room for room in zone["rooms"]}
            self.assertIn(zone["entryRoomId"], rooms)
            self.assertIn(zone["bossArenaRoomId"], rooms)
            self.assertIn(zone["rewardRoomId"], rooms)
            self.assertEqual(rooms[zone["bossArenaRoomId"]]["role"], "boss_arena")
            edges = zone["connections"]
            self.assertGreaterEqual(len(edges), 3)
            self.assertTrue(all(edge["from"] in rooms and edge["to"] in rooms for edge in edges))

    def test_optional_chapter_29_does_not_gate_final_chapter_30(self):
        optional = next(zone for zone in self.levels["zones"] if zone["chapterId"] == "29")
        final = next(zone for zone in self.levels["zones"] if zone["chapterId"] == "30")
        self.assertTrue(optional["optional"])
        self.assertFalse(final["optional"])
        self.assertNotIn("BOSS_CELESTIAL_GIANT", final["requiredBossIds"])

    def test_unreal_boss_base_loads_data_table_and_signals_telegraph_completion(self):
        header = BOSS_HEADER.read_text(encoding="utf-8")
        base_h = BOSS_BASE_H.read_text(encoding="utf-8")
        base_cpp = BOSS_BASE_CPP.read_text(encoding="utf-8")
        self.assertIn("FTableRowBase", header)
        self.assertIn("UDataTable", base_h)
        self.assertIn("LoadEncounterDefinition", base_h)
        self.assertIn("LoadEncounterDefinition", base_cpp)
        self.assertIn("OnTelegraphCompleted", base_h)
        self.assertIn("OnTelegraphCompleted.Broadcast", base_cpp)
        self.assertIn("GetCurrentHealth", base_h)
        self.assertIn("GetCurrentPhaseId", base_h)
        importer = IMPORTER.read_text(encoding="utf-8")
        self.assertIn("fill_data_table_from_csv_file", importer)
        self.assertIn("export_data_table_to_csv_file", importer)
        self.assertIn("Saved", importer)
        self.assertIn("EXPECTED_ROWS = 62", importer)


    def test_each_zone_has_a_distinct_puzzle_and_arena_brief(self):
        puzzle_ids = set()
        for zone in self.levels["zones"]:
            design = zone["levelDesign"]
            arena = zone["bossArena"]
            self.assertTrue(design["puzzleId"].strip())
            self.assertNotIn(design["puzzleId"], puzzle_ids)
            puzzle_ids.add(design["puzzleId"])
            self.assertTrue(design["puzzleDescription"].strip())
            self.assertTrue(design["explorationLoop"].strip())
            self.assertEqual(arena["bossId"], zone["bossId"])
            self.assertEqual(arena["phaseCount"], 2)
            self.assertTrue(arena["arenaConcept"].strip())
            self.assertEqual(arena["geometryStatus"], "not_generated")
            self.assertTrue(all(room["designIntent"].strip() for room in zone["rooms"]))


if __name__ == "__main__":
    unittest.main(verbosity=2)
