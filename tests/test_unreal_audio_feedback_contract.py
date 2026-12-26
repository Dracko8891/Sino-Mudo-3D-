from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo"


class AudioFeedbackContractTests(unittest.TestCase):
    def test_material_resonance_sound_is_optional_and_frequency_adaptive(self):
        header = (SRC / "Acoustics/SinoMudoAcousticComponent.h").read_text(encoding="utf-8")
        source = (SRC / "Acoustics/SinoMudoAcousticComponent.cpp").read_text(encoding="utf-8")
        self.assertIn("TObjectPtr<USoundBase> ResonanceSound", header)
        self.assertIn("UGameplayStatics::PlaySoundAtLocation", source)
        self.assertIn("Evaluated.FrequencyHz", source)
        self.assertIn("ShowResonanceFeedback", source)

    def test_threat_audio_is_distance_and_state_adaptive(self):
        header = (SRC / "AI/SinoMudoSensoryEnemy.h").read_text(encoding="utf-8")
        source = (SRC / "AI/SinoMudoSensoryEnemy.cpp").read_text(encoding="utf-8")
        self.assertIn("ThreatLoopSound", header)
        self.assertIn("SetVolumeMultiplier", source)
        self.assertIn("SetPitchMultiplier", source)
        self.assertIn("PursuitRadius", source)

    def test_echo_pulse_uses_lightweight_non_flashing_wave_rings(self):
        header = (SRC / "Game/SinoMudoHUD.h").read_text(encoding="utf-8")
        source = (SRC / "Game/SinoMudoHUD.cpp").read_text(encoding="utf-8")
        self.assertIn("ShowAcousticWave", header)
        self.assertIn("AcousticWaveTimeRemaining", header)
        self.assertIn("FCanvasLineItem", source)
        self.assertIn("Ring < 3", source)
        self.assertIn("Segment < 40", source)


if __name__ == "__main__":
    unittest.main(verbosity=2)
