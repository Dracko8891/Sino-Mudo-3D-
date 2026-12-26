import pathlib
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
SOURCE = ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo"
CHARACTER = (SOURCE / "Character/SinoMudoCharacter.cpp").read_text(encoding="utf-8")
CHARACTER_H = (SOURCE / "Character/SinoMudoCharacter.h").read_text(encoding="utf-8")
COMBAT_H = (SOURCE / "Combat/SinoMudoCombatComponent.h").read_text(encoding="utf-8")
COMBAT_CPP = (SOURCE / "Combat/SinoMudoCombatComponent.cpp").read_text(encoding="utf-8")
WARDEN_H = (SOURCE / "Combat/SinoMudoWarden.h").read_text(encoding="utf-8")
WARDEN_CPP = (SOURCE / "Combat/SinoMudoWarden.cpp").read_text(encoding="utf-8")
INPUT = (ROOT / "Unreal/SinoMudoUE5/Config/DefaultInput.ini").read_text(encoding="utf-8")
GENERATOR = (ROOT / "Unreal/SinoMudoUE5/Scripts/create_initial_wing.py").read_text(encoding="utf-8")


class UnrealCombatContractTests(unittest.TestCase):
    def test_player_owns_combat_component_and_binds_actions(self):
        self.assertIn("USinoMudoCombatComponent", CHARACTER_H)
        self.assertIn('BindAction(TEXT("LightAttack")', CHARACTER)
        self.assertIn('BindAction(TEXT("HeavyAttack")', CHARACTER)
        self.assertIn('BindAction(TEXT("Dodge")', CHARACTER)
        self.assertIn('ActionName="LightAttack",Key=LeftMouseButton', INPUT)
        self.assertIn('ActionName="HeavyAttack",Key=RightMouseButton', INPUT)
        self.assertIn('ActionName="Dodge",Key=LeftShift', INPUT)

    def test_player_attacks_are_swept_queries_with_unique_attack_ids(self):
        self.assertIn("OverlapMultiByObjectType", CHARACTER)
        self.assertIn("player_attack_%u", CHARACTER)
        self.assertIn("TargetCombat->ApplyHit", CHARACTER)
        self.assertIn("LightComboStep", CHARACTER_H)
        self.assertIn("PerformAttack(32.0f", CHARACTER)

    def test_dodge_has_bounded_invulnerability_and_cooldown(self):
        self.assertIn("GrantInvulnerability(0.32f)", CHARACTER)
        self.assertIn("DodgeCooldownRemaining = 1.05f", CHARACTER)
        self.assertIn("DodgeCooldownRemaining > 0.0f", CHARACTER)

    def test_combat_component_rejects_invalid_and_duplicate_hits(self):
        self.assertIn("FMath::IsFinite(Damage)", COMBAT_CPP)
        self.assertIn("AttackInstanceId.IsNone()", COMBAT_CPP)
        self.assertIn("RecentAttackInstances.Contains(AttackInstanceId)", COMBAT_CPP)
        self.assertIn("MaxRememberedAttackInstances = 64", COMBAT_CPP)
        self.assertIn("OnDefeated.Broadcast", COMBAT_CPP)
        self.assertIn("GrantInvulnerability", COMBAT_H)

    def test_warden_has_telegraph_recovery_and_defeat_states(self):
        for state in ("Observing", "Approaching", "Telegraphing", "Recovering", "Defeated"):
            self.assertIn(state, WARDEN_H)
        self.assertIn("TelegraphDuration = 0.85f", WARDEN_H)
        self.assertIn("RecoveryDuration = 1.25f", WARDEN_H)
        self.assertIn("ExecuteCommittedAttack", WARDEN_CPP)
        self.assertIn("TargetCombat->ApplyHit", WARDEN_CPP)
        self.assertIn("AddActorWorldOffset", WARDEN_CPP)
        self.assertIn("SetActorEnableCollision(false)", WARDEN_CPP)

    def test_generator_places_one_optional_warden_inside_arsenal(self):
        self.assertIn('"/Script/SinoMudo.SinoMudoWarden"', GENERATOR)
        self.assertIn("unreal.Vector(1000.0, -450.0, 100.0)", GENERATOR)
        self.assertIn('"Warden_Arsenal_Training"', GENERATOR)
        self.assertIn("does_asset_exist(LEVEL_PATH)", GENERATOR)


if __name__ == "__main__":
    unittest.main(verbosity=2)
