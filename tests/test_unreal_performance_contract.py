from pathlib import Path
import unittest


ROOT = Path(__file__).resolve().parents[1]
UE_ROOT = ROOT / "Unreal" / "SinoMudoUE5"


class UnrealPerformanceContractTests(unittest.TestCase):
    def test_runtime_subsystem_uses_world_tick_and_scalability_api(self):
        header = UE_ROOT / "Source/SinoMudo/Performance/SinoMudoPerformanceSubsystem.h"
        source = UE_ROOT / "Source/SinoMudo/Performance/SinoMudoPerformanceSubsystem.cpp"
        self.assertTrue(header.is_file())
        self.assertTrue(source.is_file())

        header_text = header.read_text(encoding="utf-8")
        source_text = source.read_text(encoding="utf-8")

        self.assertIn("UTickableWorldSubsystem", header_text)
        self.assertIn("SetAutomaticScalingEnabled", header_text)
        self.assertIn("SetQualityTier", header_text)
        self.assertIn("Scalability::SetQualityLevels", source_text)
        self.assertIn("ResolutionQuality", source_text)
        self.assertIn("ConsecutiveSlowWindows", source_text)
        self.assertIn("ConsecutiveStableWindows", source_text)
        initialize_body = source_text.split("bool USinoMudoPerformanceSubsystem::IsTickable()", 1)[0]
        self.assertNotIn("ApplyQualityTier();", initialize_body)
        self.assertIn("!bAutomaticScalingEnabled", source_text)

    def test_performance_system_does_not_change_gameplay_rules(self):
        source = (
            UE_ROOT / "Source/SinoMudo/Performance/SinoMudoPerformanceSubsystem.cpp"
        ).read_text(encoding="utf-8")
        forbidden = (
            "SetActorEnableCollision",
            "SetCollisionEnabled",
            "SetActorHiddenInGame",
            "SetVisibility(false)",
        )
        for token in forbidden:
            self.assertNotIn(token, source)

    def test_runtime_controller_skips_dedicated_servers(self):
        source = (
            UE_ROOT / "Source/SinoMudo/Performance/SinoMudoPerformanceSubsystem.cpp"
        ).read_text(encoding="utf-8")
        self.assertIn("NM_DedicatedServer", source)
        self.assertIn("World->IsGameWorld()", source)

    def test_character_interaction_trace_is_throttled(self):
        header = (
            UE_ROOT / "Source/SinoMudo/Character/SinoMudoCharacter.h"
        ).read_text(encoding="utf-8")
        source = (
            UE_ROOT / "Source/SinoMudo/Character/SinoMudoCharacter.cpp"
        ).read_text(encoding="utf-8")
        self.assertIn("InteractionPromptAccumulator", header)
        self.assertIn("InteractionPromptAccumulator >= 0.1f", source)
        self.assertIn("FMath::Fmod(InteractionPromptAccumulator, 0.1f)", source)

    def test_performance_documentation_exists(self):
        self.assertTrue((ROOT / "docs/PERFORMANCE_ARCHITECTURE.md").is_file())


if __name__ == "__main__":
    unittest.main()
