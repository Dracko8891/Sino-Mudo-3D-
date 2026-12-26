from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo"


class SensoryAIContractTests(unittest.TestCase):
    def test_enemy_reacts_only_to_acoustic_stimuli(self):
        source = (SRC / "AI/SinoMudoSensoryEnemy.cpp").read_text(encoding="utf-8")
        header = (SRC / "AI/SinoMudoSensoryEnemy.h").read_text(encoding="utf-8")
        self.assertIn("AcousticStimulusReceived.AddDynamic", source)
        self.assertIn("HandleAcousticStimulus", source)
        self.assertIn("ESinoMudoSensoryState::Investigate", source)
        self.assertIn("ESinoMudoSensoryState::Alert", source)
        self.assertIn("ESinoMudoSensoryState::Pursue", source)
        self.assertIn("AI->MoveToLocation", source)
        self.assertNotIn("LineTrace", source)
        self.assertIn("SetActorTickInterval", source)
        self.assertIn("FarUpdateInterval", header)

    def test_enemy_defeat_is_saved_in_checkpoint_progression(self):
        enemy = (SRC / "AI/SinoMudoSensoryEnemy.cpp").read_text(encoding="utf-8")
        progress = (SRC / "World/SinoMudoProgressionComponent.h").read_text(encoding="utf-8")
        save = (SRC / "Game/SinoMudoSaveGame.h").read_text(encoding="utf-8")
        subsystem = (SRC / "Game/SinoMudoSaveSubsystem.cpp").read_text(encoding="utf-8")
        self.assertIn("MarkSensoryEnemyDefeated", enemy)
        self.assertIn("DefeatedSensoryEnemies", progress)
        self.assertIn("DefeatedSensoryEnemies", save)
        self.assertIn("CurrentSaveSchema = 4", subsystem)
        self.assertIn("SaveSchemaVersion < 2", subsystem)
        self.assertIn("RefreshSavedProgressionState", enemy)
        self.assertIn("RefreshSavedProgressionState", (SRC / "Character/SinoMudoCharacter.cpp").read_text(encoding="utf-8"))


if __name__ == "__main__":
    unittest.main(verbosity=2)
