from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]
UE = ROOT / "Unreal/SinoMudoUE5"
SRC = UE / "Source/SinoMudo"


class UnrealAcousticsContractTests(unittest.TestCase):
    def test_event_driven_registry_and_no_component_tick(self):
        component = (SRC / "Acoustics/SinoMudoAcousticComponent.cpp").read_text(encoding="utf-8")
        subsystem = (SRC / "Acoustics/SinoMudoAcousticSubsystem.cpp").read_text(encoding="utf-8")
        self.assertIn("PrimaryComponentTick.bCanEverTick = false", component)
        self.assertIn("RegisterListener", component)
        self.assertIn("UnregisterListener", component)
        self.assertIn("DistanceFactor", subsystem)
        self.assertIn("CalculatePathTransmission", subsystem)
        self.assertIn("AcousticStimulusReceived.Broadcast", component)

    def test_three_material_profiles_and_frequency_matching(self):
        component = (SRC / "Acoustics/SinoMudoAcousticComponent.cpp").read_text(encoding="utf-8")
        for token in ("BasaltAbsorptive", "SlateConductive", "AgedCopper"):
            self.assertIn(token, component)
        self.assertIn("return 0.18f", component)
        self.assertIn("return 0.88f", component)
        self.assertIn("return 0.94f", component)
        self.assertIn("FrequencyErrorHz <= FrequencyToleranceHz", component)
        header = (SRC / "Acoustics/SinoMudoAcousticComponent.h").read_text(encoding="utf-8")
        mechanism_h = (SRC / "World/SinoMudoResonanceMechanism.h").read_text(encoding="utf-8")
        mechanism_cpp = (SRC / "World/SinoMudoResonanceMechanism.cpp").read_text(encoding="utf-8")
        self.assertIn("FSinoMudoResonanceDetectedEvent", header)
        self.assertIn("ResonanceDetected.Broadcast", component)
        self.assertIn("USinoMudoAcousticComponent", mechanism_h)
        self.assertIn("HandleAcousticResonance", mechanism_cpp)

    def test_player_echo_pulse_emits_acoustic_event(self):
        header = (SRC / "Character/SinoMudoCharacter.h").read_text(encoding="utf-8")
        source = (SRC / "Character/SinoMudoCharacter.cpp").read_text(encoding="utf-8")
        self.assertIn("USinoMudoAcousticComponent", header)
        self.assertIn("EmitAcousticEvent(ESinoMudoAcousticEvent::EchoPulse", source)

    def test_low_cost_renderer_and_tsr_defaults(self):
        engine = (UE / "Config/DefaultEngine.ini").read_text(encoding="utf-8")
        scalability = (UE / "Config/DefaultScalability.ini").read_text(encoding="utf-8")
        performance = (SRC / "Performance/SinoMudoPerformanceSubsystem.cpp").read_text(encoding="utf-8")
        for token in ("r.DynamicGlobalIlluminationMethod=0", "r.ReflectionMethod=0", "r.Shadow.Virtual.Enable=0", "r.DefaultFeature.AntiAliasing=4"):
            self.assertIn(token, engine)
        self.assertIn("sg.ViewDistanceQuality=1", scalability)
        self.assertIn("r.VolumetricFog=0", scalability)
        self.assertIn('SetIntCVar(TEXT("r.AntiAliasingMethod"), 4)', performance)

    def test_enemy_hears_and_investigates_acoustic_events_with_distance_tick_throttling(self):
        header = (SRC / "Combat/SinoMudoWarden.h").read_text(encoding="utf-8")
        source = (SRC / "Combat/SinoMudoWarden.cpp").read_text(encoding="utf-8")
        self.assertIn("InvestigatingSound", header)
        self.assertIn("HandleAcousticStimulus", source)
        self.assertIn("AcousticStimulusReceived.AddDynamic", source)
        self.assertIn("SetActorTickInterval", source)
        self.assertIn("LastHeardLocation", source)

    def test_interactable_bell_emits_procedural_audio_and_acoustic_pulse(self):
        header = (SRC / "Acoustics/SinoMudoAcousticBell.h").read_text(encoding="utf-8")
        source = (SRC / "Acoustics/SinoMudoAcousticBell.cpp").read_text(encoding="utf-8")
        self.assertIn("ISinoMudoInteractable", header)
        self.assertIn("StrikeBell", source)
        self.assertIn("USoundWaveProcedural", source)
        self.assertIn("ESinoMudoAcousticEvent::Bell", source)

    def test_datatable_row_structs_match_generated_content_schema(self):
        types = (SRC / "Content/SinoMudoContentTypes.h").read_text(encoding="utf-8")
        self.assertIn("FSinoMudoNarrativeRow", types)
        self.assertIn("FSinoMudoMaterialPuzzleRow", types)
        self.assertIn("FTableRowBase", types)

    def test_build_module_declares_ai_dependencies(self):
        build = (SRC / "SinoMudo.Build.cs").read_text(encoding="utf-8")
        self.assertIn('"AIModule"', build)
        self.assertIn('"NavigationSystem"', build)


if __name__ == "__main__":
    unittest.main(verbosity=2)
