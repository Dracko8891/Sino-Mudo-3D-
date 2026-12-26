import pathlib
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
SCRIPT = (ROOT / "Unreal/SinoMudoUE5/Scripts/assemble_playable_castle.py").read_text(encoding="utf-8")


class PlayableCastleAssemblyContractTests(unittest.TestCase):
    def test_required_actors_and_transforms(self):
        expected = (
            ("/Script/SinoMudo.SinoMudoEastArsenalBlockout", "(0.0, 0.0, 0.0)", "SM_EastArsenal_Blockout"),
            ("/Script/SinoMudo.SinoMudoFinalVaultBlockout", "(0.0, 5200.0, -300.0)", "SM_FinalVault_Blockout"),
            ("/Script/SinoMudo.SinoMudoFinalBellEncounter", "(0.0, 6200.0, -250.0)", "SM_FinalBell_Encounter"),
            ("/Script/NavigationSystem.NavMeshBoundsVolume", "(0.0, 3100.0, 0.0)", "SM_Castle_NavMeshBounds"),
            ("/Script/Engine.DirectionalLight", "(0.0, 2600.0, 1800.0)", "SM_Castle_Moonlight"),
            ("/Script/Engine.ExponentialHeightFog", "(0.0, 2600.0, 0.0)", "SM_Castle_AtmosphericFog"),
        )
        for class_path, location, label in expected:
            self.assertIn(class_path, SCRIPT)
            self.assertIn(location, SCRIPT)
            self.assertIn(label, SCRIPT)

    def test_game_mode_is_set(self):
        self.assertIn('GAME_MODE_PATH = "/Script/SinoMudo.SinoMudoGameMode"', SCRIPT)
        self.assertIn('set_editor_property("default_game_mode", game_mode_class)', SCRIPT)

    def test_preflight_duplicate_guard_and_rollback(self):
        self.assertIn("_load_required_classes()", SCRIPT)
        self.assertIn("_existing_labels()", SCRIPT)
        self.assertIn("Montagem cancelada", SCRIPT)
        self.assertIn("destroy_actor(actor)", SCRIPT)
        self.assertNotIn("new_level(", SCRIPT)
        self.assertNotIn("delete_asset(", SCRIPT)

    def test_navmesh_lighting_and_fog_configuration(self):
        self.assertIn("set_actor_scale3d(unreal.Vector(35.0, 35.0, 8.0))", SCRIPT)
        self.assertIn("unreal.DirectionalLightComponent", SCRIPT)
        self.assertIn('set_editor_property("intensity", 3.0)', SCRIPT)
        self.assertIn("unreal.ExponentialHeightFogComponent", SCRIPT)
        self.assertIn('set_editor_property("fog_density", 0.018)', SCRIPT)
        self.assertIn("save_current_level()", SCRIPT)


if __name__ == "__main__":
    unittest.main(verbosity=2)
