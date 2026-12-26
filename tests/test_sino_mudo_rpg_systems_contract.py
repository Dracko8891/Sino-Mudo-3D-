import csv
import pathlib
import unittest

ROOT=pathlib.Path(__file__).resolve().parents[1]
SRC=ROOT/"Unreal/SinoMudoUE5/Source/SinoMudo"

class SinoMudoRemainingRPGContracts(unittest.TestCase):
    def read(self, relative):
        return (SRC/relative).read_text(encoding="utf-8")

    def test_stats_component_and_save_schema(self):
        header=self.read("Stats/SinoMudoStatsComponent.h")
        cpp=self.read("Stats/SinoMudoStatsComponent.cpp")
        save=self.read("Game/SinoMudoSaveGame.h")
        subsystem=self.read("Game/SinoMudoSaveSubsystem.cpp")
        for token in ("Level","Experience","MaxHP","CurrentHP","MaxMP","CurrentMP","Hearts","STR","CON","INT","LCK","bPoisoned","bCursed","bPetrified"):
            self.assertIn(token,header)
        for token in ("AddExperience","GetPhysicalDamage","GetMagicDamage","GetRareDropMultiplier","GetDamageReduction","RestoreSnapshot"):
            self.assertIn(token,cpp)
        for token in ("RPGLevel","RPGCurrentHP","RPGCurrentMP","RPGSTR","RPGCON","RPGINT","RPGLCK"):
            self.assertIn(token,save)
            self.assertIn(token,subsystem)
        self.assertIn("CurrentSaveSchema = 5",subsystem)

    def test_directional_command_buffer_covers_eight_spells(self):
        header=self.read("Spells/SinoMudoCommandBufferComponent.h")
        cpp=self.read("Spells/SinoMudoCommandBufferComponent.cpp")
        self.assertIn("InputGapWindow=0.45f",header)
        for token in ("PushHorizontalInput","PushDiagonalInput","PushHoldUp","PushJumpReleased"):
            self.assertIn(token,header)
        for token in ("summon_spirit","dark_metamorphosis","hellfire","tetra_spirit","soul_steal","wolf_charge","wing_smash","sword_brothers"):
            self.assertIn(token,cpp)
        for cost in ("Spend(5.0f)","Spend(10.0f)","Spend(15.0f)","Spend(20.0f)","Spend(50.0f)","Spend(30.0f)"):
            self.assertIn(cost,cpp)

    def test_form_skills_and_progressive_upgrades(self):
        header=self.read("Forms/SinoMudoFormComponent.h")
        cpp=self.read("Forms/SinoMudoFormComponent.cpp")
        for token in ("PerformWolfCharge","PerformMistGasCloud","PerformBatFire","EmitBatSonar","PerformWingSmash","PerformEchoWave","SetForceEchoUnlocked","SetWolfPowerRank","SetMistPowerRank"):
            self.assertIn(token,header)
            self.assertIn(token,cpp)
        self.assertIn("MistDurationRemaining",cpp)
        self.assertIn("bPetrified?2.0f",self.read("Stats/SinoMudoStatsComponent.cpp"))
        self.assertIn("WolfPowerRank",cpp)

    def test_familiar_progression_and_rare_variants(self):
        header=self.read("Familiars/SinoMudoFamiliarComponent.h")
        cpp=self.read("Familiars/SinoMudoFamiliarComponent.cpp")
        for token in ("GuideFairy","SingingFairy","ElementalIncubus","MaskedImp","AutonomousSword","EchoBat","DrainingWraith"):
            self.assertIn(token,header+cpp)
        for token in ("sword_brothers","rest_song","synchronized_bats","life_drain","GrantCombatExperience"):
            self.assertIn(token,cpp)
        self.assertIn("RestMelodyCooldown",header)

    def test_inventory_slots_icons_combos_and_map_save(self):
        invh=self.read("Inventory/SinoMudoInventoryComponent.h")
        invc=self.read("Inventory/SinoMudoInventoryComponent.cpp")
        relich=self.read("Relics/SinoMudoRelicSubsystem.h")
        relicc=self.read("Relics/SinoMudoRelicSubsystem.cpp")
        save=self.read("Game/SinoMudoSaveGame.h")
        for token in ("RightHand","LeftHand","Head","Armor","Cape","AccessoryOne","AccessoryTwo"):
            self.assertIn(token,invh)
        for token in ("ActivateShieldRodCombo","GetItemIconAssetPath","GetItemMeshAssetPath","GetWeaponHitCount"):
            self.assertIn(token,invc)
        for token in ("GetMapCompletionPercent","CanEnterInvertedCastle","DiscoverRoom"):
            self.assertIn(token,relich+relicc)
        for token in ("NormalCastleRooms","InvertedCastleRooms","UnlockedRelicIds"):
            self.assertIn(token,save)

    def test_map_room_weights_sum_to_200_6_percent(self):
        rows=list(csv.DictReader((ROOT/"Unreal/SinoMudoUE5/Content/DataTables/CastleProgression/DT_SinoMudo_MapRooms.csv").open(encoding="utf-8",newline="")))
        normal=sum(float(r["MapPercent"]) for r in rows if r["CastleLayer"]=="Normal")
        inverted=sum(float(r["MapPercent"]) for r in rows if r["CastleLayer"]=="Inverted")
        self.assertAlmostEqual(normal,100.0,places=2)
        self.assertAlmostEqual(inverted,100.6,places=2)

    def test_asset_importer_and_hud_are_connected(self):
        importer=(ROOT/"Unreal/SinoMudoUE5/Scripts/import_gothic_obj_assets.py").read_text(encoding="utf-8")
        hud=self.read("Game/SinoMudoHUD.cpp")
        character=self.read("Character/SinoMudoCharacter.cpp")
        self.assertIn("Meshes/Equipment",importer)
        self.assertIn("UI/Icons",importer)
        self.assertIn("GetItemIconAssetPath",hud)
        self.assertIn("ActivateShieldRodCombo",character)

if __name__=="__main__":
    unittest.main(verbosity=2)
