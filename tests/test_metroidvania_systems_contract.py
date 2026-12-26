from pathlib import Path
import unittest
ROOT=Path(__file__).resolve().parents[1]
SRC=ROOT/"Unreal/SinoMudoUE5/Source/SinoMudo"
class MetroidvaniaSystemsContract(unittest.TestCase):
 def read(self,p): return (SRC/p).read_text(encoding="utf-8")
 def test_forms(self):
  h=self.read("Forms/SinoMudoFormComponent.h");c=self.read("Forms/SinoMudoFormComponent.cpp")
  for x in ("Wolf","Mist","Bat","Human","CurrentMP","UnlockedForms"):self.assertIn(x,h)
  for x in ("MOVE_Flying","SetCapsuleHalfHeight","GravityScale","MaxWalkSpeed","PerformWolfCharge","EmitBatSonar","RegenerateMP","ECC_GameTraceChannel2"):self.assertIn(x,c)
 def test_familiars(self):
  h=self.read("Familiars/SinoMudoFamiliarBase.h");c=self.read("Familiars/SinoMudoFamiliarComponent.cpp")
  for x in ("GuideFairy","SingingFairy","ElementalIncubus","MaskedImp","AutonomousSword","EchoBat","DrainingWraith"):self.assertIn(x,h)
  for x in ('"rest_song"','"fire"','"ice"','"thunder"','"synchronized_bats"','"life_drain"','"equipped_blade"'):self.assertIn(x,c)
  self.assertIn("TickInterval=0.0667f",self.read("Familiars/SinoMudoFamiliarBase.cpp"))
 def test_inventory_save_hud(self):
  h=self.read("Inventory/SinoMudoInventoryComponent.h")
  for x in ("RightHand","LeftHand","Head","Armor","Cape","AccessoryOne","AccessoryTwo","Dagger","Axe","FireFlask","SonicBoomerang","StasisChronometer","DoubleJump","VerticalSuperJump","SealKey","DamageOrb","IdentificationScroll"):self.assertIn(x,h)
  invcpp=self.read("Inventory/SinoMudoInventoryComponent.cpp")
  for x in ("UseSubWeapon","ActivateRelic","GetWeaponDamageMultiplier","GetMagicGuardMultiplier","consumable_doubler","StasisHandle"):self.assertIn(x,invcpp)
  fam=self.read("Familiars/SinoMudoFamiliarComponent.cpp")
  for x in ("RestoreHealth","Revive","ClearDebuffs","Noturno Acústico","RemoteSwitch","FragileBarrier","EchoSwarm","ApplyFamiliarHit"):self.assertIn(x,fam)
  self.assertIn("SetRPGStatus",self.read("Game/SinoMudoHUD.h"))
  save=self.read("Game/SinoMudoSaveGame.h");sub=self.read("Game/SinoMudoSaveSubsystem.cpp")
  self.assertIn("SaveSchemaVersion = 4",save);self.assertIn("CurrentSaveSchema = 4",sub)
  for x in ("UnlockedForms","FamiliarProgress","EquippedItems","UnlockedRelics","Consumables","ActiveFamiliarId"):self.assertIn(x,save);self.assertIn(x,sub)
 def test_keys_and_renderer(self):
  char=self.read("Character/SinoMudoCharacter.cpp");ini=(ROOT/"Unreal/SinoMudoUE5/Config/DefaultInput.ini").read_text()
  for x in ("FormWolf","FormMist","FormBat","FormHuman"):self.assertIn(x,char);self.assertIn(x,ini)
  eng=(ROOT/"Unreal/SinoMudoUE5/Config/DefaultEngine.ini").read_text()
  self.assertIn("r.DynamicGlobalIlluminationMethod=0",eng);self.assertIn("r.Shadow.Virtual.Enable=0",eng)
  self.assertIn("Channel=ECC_GameTraceChannel1",eng);self.assertIn("Channel=ECC_GameTraceChannel2",eng)
  perf=self.read("Familiars/SinoMudoFamiliarComponent.cpp");self.assertIn("TickInterval=0.0667f",perf)
if __name__=="__main__":unittest.main()
