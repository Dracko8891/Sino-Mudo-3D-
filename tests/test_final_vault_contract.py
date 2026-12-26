import pathlib
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
SOURCE = ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo"
CONFIG = ROOT / "Unreal/SinoMudoUE5/Config/DefaultEngine.ini"
NARRATIVE = ROOT / "Unreal/SinoMudoUE5/Content/DataTables/EastArsenal/DT_SinoMudo_EastArsenal_Narrative.csv"


class FinalVaultContractTests(unittest.TestCase):
    def test_east_arsenal_north_portal_is_open_and_named(self):
        source = (SOURCE / "World/SinoMudoEastArsenalBlockout.cpp").read_text(encoding="utf-8")
        self.assertIn("East_Vault_NorthLeft", source)
        self.assertIn("East_Vault_NorthRight", source)
        self.assertNotIn('AddWall(0.0f, 52.0f, 12.0f, 0.30f, -3.0f, TEXT("East_Vault_NorthWall"))', source)

    def test_final_room_has_collision_static_geometry_and_encounter_child(self):
        header = (SOURCE / "World/SinoMudoFinalVaultBlockout.h").read_text(encoding="utf-8")
        cpp = (SOURCE / "World/SinoMudoFinalVaultBlockout.cpp").read_text(encoding="utf-8")
        self.assertIn("ASinoMudoFinalVaultBlockout", header)
        self.assertIn("SetChildActorClass(ASinoMudoFinalBellEncounter::StaticClass())", cpp)
        self.assertIn("PrimaryActorTick.bCanEverTick = false", cpp)
        self.assertIn("EComponentMobility::Static", cpp)
        self.assertIn("ECollisionEnabled::QueryAndPhysics", cpp)
        self.assertIn("FinalVault_SouthLintel", cpp)
        self.assertIn("FVector(-575.0f, 0.0f, 225.0f)", cpp)
        self.assertIn("FVector(575.0f, 0.0f, 225.0f)", cpp)
        self.assertIn("FVector(0.0f, 1100.0f, 0.0f)", cpp)

    def test_final_encounter_is_three_step_event_driven_and_completes_demo(self):
        header = (SOURCE / "World/SinoMudoFinalBellEncounter.h").read_text(encoding="utf-8")
        cpp = (SOURCE / "World/SinoMudoFinalBellEncounter.cpp").read_text(encoding="utf-8")
        self.assertIn("PrimaryActorTick.bCanEverTick = false", cpp)
        self.assertIn("AcousticStimulusReceived.AddDynamic", cpp)
        self.assertIn("{220.0f, 440.0f, 660.0f}", cpp)
        self.assertIn("CompleteDemo(this)", cpp)
        self.assertIn("LORE_FINAL_001", cpp)
        self.assertIn("LORE_FINAL_003", cpp)
        game_mode = (SOURCE / "Game/SinoMudoGameMode.cpp").read_text(encoding="utf-8")
        self.assertIn('ShowNarrativeRow(TEXT("LORE_FINAL_004")', game_mode)

    def test_hud_displays_objective_subtitles_and_data_table_narrative(self):
        header = (SOURCE / "Game/SinoMudoHUD.h").read_text(encoding="utf-8")
        cpp = (SOURCE / "Game/SinoMudoHUD.cpp").read_text(encoding="utf-8")
        self.assertIn("SetObjectiveText", header)
        self.assertIn("ShowNarrativeRow", header)
        self.assertIn("GetNarrativeEntry", cpp)
        self.assertIn("SubtitleText", cpp)
        self.assertIn("ObjectiveText", cpp)
        self.assertIn("ShowDemoComplete", header)
        character = (SOURCE / "Character/SinoMudoCharacter.cpp").read_text(encoding="utf-8")
        character_header = (SOURCE / "Character/SinoMudoCharacter.h").read_text(encoding="utf-8")
        input_config = (ROOT / "Unreal/SinoMudoUE5/Config/DefaultInput.ini").read_text(encoding="utf-8")
        self.assertIn("EchoFrequencyHz", character_header)
        self.assertIn("EchoFrequencyHz, 1.0f, PulseRadius", character)
        for action in ("EchoToneLow", "EchoToneMid", "EchoToneHigh"):
            self.assertIn(action, character)
            self.assertIn(action, input_config)

    def test_narrative_rows_and_performance_budget(self):
        narrative = NARRATIVE.read_text(encoding="utf-8")
        for row in ("LORE_FINAL_001", "LORE_FINAL_002", "LORE_FINAL_003", "LORE_FINAL_004"):
            self.assertIn(row, narrative)
        config = CONFIG.read_text(encoding="utf-8")
        self.assertIn("r.DynamicGlobalIlluminationMethod=0", config)
        self.assertIn("r.Shadow.Virtual.Enable=0", config)
        self.assertIn("r.ScreenPercentage=70", config)


if __name__ == "__main__":
    unittest.main(verbosity=2)
