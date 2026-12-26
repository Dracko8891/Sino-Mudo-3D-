import json
import pathlib
import re
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
GRAPH = json.loads((ROOT / "world" / "initial-wing.json").read_text(encoding="utf-8"))
BLOCKOUT = (ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/World/SinoMudoBlockout.cpp").read_text(encoding="utf-8")
CHARACTER = (ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/Character/SinoMudoCharacter.cpp").read_text(encoding="utf-8")
BUILD_SCRIPT = (ROOT / "Unreal/SinoMudoUE5/Scripts/build_windows.ps1").read_text(encoding="utf-8")


class UnrealBlockoutContractTests(unittest.TestCase):
    def setUp(self):
        self.stair = next(edge for edge in GRAPH["connections"] if edge["id"] == "main_stair")
        self.opening = self.stair["stair"]["opening"]

    def test_stair_count_and_rise_match_world_graph(self):
        count_match = re.search(r"constexpr int32 StepCount = (\d+);", BLOCKOUT)
        self.assertIsNotNone(count_match, "C++ stair count declaration is missing")
        self.assertEqual(int(count_match.group(1)), self.stair["stair"]["riser_count"])
        rise_cm = 500.0 / int(count_match.group(1))
        self.assertAlmostEqual(rise_cm * int(count_match.group(1)), self.stair["stair"]["floor_to_floor"] * 100.0, places=5)

    def test_last_tread_center_matches_architectural_portal(self):
        match = re.search(
            r"const float Y = ([0-9.]+)f - \(\(Index \+ 0\.5f\) \* ([0-9.]+)f\);",
            BLOCKOUT,
        )
        self.assertIsNotNone(match, "Expected explicit linear stair tread placement")
        base_cm, tread_cm = map(float, match.groups())
        count = self.stair["stair"]["riser_count"]
        last_center_cm = base_cm - ((count - 0.5) * tread_cm)
        self.assertAlmostEqual(last_center_cm, self.stair["portal"]["z"] * 100.0, places=4)

        first_center_cm = base_cm - (0.5 * tread_cm)
        half_width_cm = self.stair["stair"]["width"] * 50.0
        x_center_cm = self.stair["portal"]["x"] * 100.0
        arsenal = next(room for room in GRAPH["rooms"] if room["id"] == "arsenal_east")
        self.assertGreaterEqual(x_center_cm - half_width_cm, arsenal["bounds"]["x_min"] * 100.0)
        self.assertLessEqual(x_center_cm + half_width_cm, arsenal["bounds"]["x_max"] * 100.0)
        self.assertGreater(first_center_cm, arsenal["bounds"]["z_min"] * 100.0)
        self.assertLess(first_center_cm, arsenal["bounds"]["z_max"] * 100.0)

    def test_upper_landing_connects_tread_without_closing_stairwell(self):
        match = re.search(
            r"AddFloor\(9\.75f, 13\.05f, (-?[0-9.]+)f, (-?[0-9.]+)f, 5, "
            r'TEXT\("Floor_UpperEastStairLanding"\)\);',
            BLOCKOUT,
        )
        self.assertIsNotNone(match, "Explicit upper stair landing is missing")
        landing_min, landing_max = map(float, match.groups())
        self.assertAlmostEqual(landing_min, self.opening["z_min"], places=4)
        self.assertAlmostEqual(landing_max, self.stair["portal"]["z"] + self.stair["stair"]["tread"] / 2.0, places=4)
        self.assertLess(landing_max, self.opening["z_max"], "Landing must not fill the stairwell void")
        self.assertAlmostEqual(9.75, self.opening["x_min"], places=4)
        self.assertAlmostEqual(13.05, self.opening["x_max"], places=4)

    def test_player_has_visible_non_colliding_proxy_meshes(self):
        for part in ("BodyVisual", "HeadVisual", "LeftArmVisual", "RightArmVisual", "LeftLegVisual", "RightLegVisual"):
            self.assertIn(f'TEXT("{part}")', CHARACTER, f"Missing player proxy component: {part}")
        self.assertIn("ConfigureVisualPart", CHARACTER)
        self.assertIn("ECollisionEnabled::NoCollision", CHARACTER)

    def test_windows_build_script_has_safe_dry_run_and_version_gate(self):
        self.assertIn("[switch]$DryRun", BUILD_SCRIPT)
        self.assertIn("DRY RUN: no build process was started.", BUILD_SCRIPT)
        self.assertIn("$Version.MajorVersion -ne 5 -or $Version.MinorVersion -ne 9", BUILD_SCRIPT)
        self.assertIn("Saved\\BuildLogs", BUILD_SCRIPT)
        self.assertIn("$BuildExitCode = 1", BUILD_SCRIPT)
        self.assertNotIn("-Clean", BUILD_SCRIPT)



    def test_stair_tread_width_depth_and_collision_are_explicit(self):
        self.assertIn("FVector(1140.0f, Y, Z)", BLOCKOUT)
        self.assertIn("FVector(2.70f, 0.30f, RiseCm / 100.0f)", BLOCKOUT)
        self.assertIn("ECollisionEnabled::QueryAndPhysics", BLOCKOUT)
        self.assertIn('SetCollisionProfileName(TEXT("BlockAll"))', BLOCKOUT)

    def test_upper_gallery_is_split_around_the_stairwell_void(self):
        for component in (
            "Floor_UpperEastWestStrip",
            "Floor_UpperEastEastStrip",
            "Floor_UpperEastSouthStrip",
            "Floor_UpperEastNorthStrip",
            "Floor_UpperEastStairLanding",
        ):
            self.assertIn(component, BLOCKOUT)
        self.assertNotIn('AddFloor(5, 15, -12, 12, 5, TEXT("Floor_UpperEastGallery"))', BLOCKOUT)

    def test_level_generator_is_non_destructive_and_places_entry_spawn(self):
        script = (ROOT / "Unreal/SinoMudoUE5/Scripts/create_initial_wing.py").read_text(encoding="utf-8")
        self.assertIn("does_asset_exist(LEVEL_PATH)", script)
        self.assertIn("Refusing to overwrite", script)
        self.assertIn("PlayerStart_Entrance", script)
        self.assertIn("unreal.Vector(0.0, 900.0, 110.0)", script)
        self.assertIn("unreal.Rotator(0.0, -90.0, 0.0)", script)
        self.assertIn("save_current_level()", script)
        self.assertIn("SinoMudoResonanceMechanism", script)
        self.assertIn('set_editor_property("mechanism_id", "chapel_echo_pattern")', script)
        self.assertIn('set_editor_property("granted_ability_id", "echo_pulse")', script)
        self.assertIn('set_editor_property("required_ability_id", "echo_pulse")', script)
        self.assertIn('set_editor_property("shortcut_id", "east_gallery_service_route")', script)
        self.assertIn('"Gate_EastGallery_Resonance"', script)
        self.assertIn("SinoMudoResonanceMarker", script)
        self.assertIn('set_editor_property("marker_id", "west_gallery_echo")', script)
        self.assertIn('set_editor_property("area_id", "gallery_west")', script)

    def test_player_movement_has_explicit_traversal_parameters(self):
        self.assertIn("MaxStepHeight = 45.0f", CHARACTER)
        self.assertIn("SetWalkableFloorAngle(48.0f)", CHARACTER)
        self.assertIn("MaxWalkSpeed = 420.0f", CHARACTER)


    def test_contextual_interaction_prompt_is_connected_to_hud(self):
        hud_header = (ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/Game/SinoMudoHUD.h").read_text(encoding="utf-8")
        hud_source = (ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/Game/SinoMudoHUD.cpp").read_text(encoding="utf-8")
        character_header = (ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/Character/SinoMudoCharacter.h").read_text(encoding="utf-8")
        self.assertIn("SetInteractionPrompt", hud_header)
        self.assertIn("InteractionPrompt", hud_header)
        self.assertIn("InteractionPrompt.IsEmpty()", hud_source)
        self.assertIn("UpdateInteractionPrompt", character_header)
        self.assertIn("Execute_GetInteractionPrompt", CHARACTER)
        self.assertIn('[E] {0}', CHARACTER)
        self.assertIn("UpdateInteractionPrompt();", CHARACTER)

    def test_echo_pulse_reveals_discovery_markers(self):
        character = CHARACTER
        marker = (ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/World/SinoMudoResonanceMarker.cpp").read_text(encoding="utf-8")
        input_config = (ROOT / "Unreal/SinoMudoUE5/Config/DefaultInput.ini").read_text(encoding="utf-8")
        self.assertIn('BindAction(TEXT("EchoPulse")', character)
        self.assertIn('FName(TEXT("echo_pulse"))', character)
        self.assertIn("RevealForDuration", character)
        self.assertIn("SetTimer", marker)
        self.assertIn("MarkAreaDiscovered(AreaId)", marker)
        self.assertIn("IsAreaDiscovered(AreaId)", marker)
        hud_header = (ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/Game/SinoMudoHUD.h").read_text(encoding="utf-8")
        hud_source = (ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/Game/SinoMudoHUD.cpp").read_text(encoding="utf-8")
        self.assertIn("ShowAbilityFeedback", hud_header)
        self.assertIn("PULSO DE ECO AINDA NAO DESBLOQUEADO", hud_source)
        self.assertIn("IsAreaDiscovered(AreaId)", marker)
        self.assertIn('ActionName="EchoPulse",Key=Q', input_config)

    def test_locked_gate_requires_the_persisted_ability(self):
        gate = (ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/World/SinoMudoGate.cpp").read_text(encoding="utf-8")
        gate_header = (ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/World/SinoMudoGate.h").read_text(encoding="utf-8")
        self.assertIn("Mecanismo bloqueado", gate)
        self.assertIn("ActorHasAbility(Interactor, RequiredAbilityId)", gate)
        self.assertIn("RequiredAbilityId", gate_header)
        self.assertIn("bIsUnlocked || ActorHasAbility", gate)
        self.assertIn("MarkShortcutOpened(ShortcutId)", gate)
        self.assertIn("IsShortcutOpened(ShortcutId)", gate)
        self.assertIn("RestoreProgressionState", gate)
        self.assertIn("SynchronizeProgressionWorldState();", CHARACTER)

    def test_resonance_mechanism_grants_a_persistable_ability(self):
        mechanism = (ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/World/SinoMudoResonanceMechanism.cpp").read_text(encoding="utf-8")
        mechanism_header = (ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/World/SinoMudoResonanceMechanism.h").read_text(encoding="utf-8")
        progression = (ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/World/SinoMudoProgressionComponent.h").read_text(encoding="utf-8")
        save_game = (ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/Game/SinoMudoSaveGame.h").read_text(encoding="utf-8")
        self.assertIn("MarkMechanismActivated(MechanismId)", mechanism)
        self.assertIn("GrantAbility(GrantedAbilityId)", mechanism)
        self.assertIn("ShowAbilityUnlockedFeedback", mechanism)
        hud = (ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo/Game/SinoMudoHUD.cpp").read_text(encoding="utf-8")
        self.assertIn("HABILIDADE ADQUIRIDA", hud)
        self.assertIn("MechanismId", mechanism_header)
        self.assertIn("GrantedAbilityId", mechanism_header)
        self.assertIn("SaveGame", progression)
        self.assertIn("UnlockedAbilities", save_game)
        self.assertIn("ActivatedMechanisms", save_game)

    def test_progression_contract_matches_runtime_content_ids(self):
        progression = json.loads((ROOT / "world" / "initial-wing-progression.json").read_text(encoding="utf-8"))
        mechanism = progression["mechanisms"][0]
        gate = progression["gates"][0]
        self.assertEqual(mechanism["grants_ability"], "echo_pulse")
        self.assertEqual(gate["required_ability"], "echo_pulse")
        self.assertEqual(mechanism["id"], "chapel_echo_pattern")
        self.assertEqual(progression["resonance_markers"][0]["id"], "west_gallery_echo")
        self.assertEqual(progression["resonance_markers"][0]["area_id"], "gallery_west")

if __name__ == "__main__":
    unittest.main(verbosity=2)
