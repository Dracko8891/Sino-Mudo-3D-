import pathlib
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
SRC = ROOT / "Unreal/SinoMudoUE5/Source/SinoMudo"
WEB = ROOT / "prototype/index.html"

class SinoMudoRPGContracts(unittest.TestCase):
    def test_native_rpg_components_are_wired(self):
        character = (SRC / "Character/SinoMudoCharacter.cpp").read_text(encoding="utf-8")
        header = (SRC / "Character/SinoMudoCharacter.h").read_text(encoding="utf-8")
        for token in ("USinoMudoFormComponent", "USinoMudoFamiliarComponent", "USinoMudoInventoryComponent"):
            self.assertIn(token, character)
        for key in ("EKeys::Tab", "EKeys::I", "EKeys::Escape"):
            self.assertIn(key, character)
        self.assertIn("ToggleInventoryMenu", header)
        self.assertIn("ImportedAnimationClass", header)

    def test_native_hud_has_pause_inventory_hp_mp_and_hearts(self):
        header = (SRC / "Game/SinoMudoHUD.h").read_text(encoding="utf-8")
        cpp = (SRC / "Game/SinoMudoHUD.cpp").read_text(encoding="utf-8")
        for token in ("ToggleRPGMenu", "SetCombatStatus", "RPGCurrentHP", "RPGHearts"):
            self.assertIn(token, header)
        for token in ("INVENTÁRIO DO ARQUIVISTA", "JOGO PAUSADO", "MP %.0f/%.0f", "HP %.0f/%.0f"):
            self.assertIn(token, cpp)

    def test_save_subsystem_persists_rpg_progress(self):
        cpp = (SRC / "Game/SinoMudoSaveSubsystem.cpp").read_text(encoding="utf-8")
        for token in ("UnlockedForms", "FamiliarProgress", "ActiveFamiliarId", "EquippedItems", "UnlockedRelics", "Consumables", "Hearts"):
            self.assertIn(token, cpp)

    def test_browser_has_forms_combat_inventory_and_local_save(self):
        html = WEB.read_text(encoding="utf-8")
        for token in ('e.code==="KeyZ"', 'e.code==="KeyX"', 'e.code==="KeyC"', 'e.code==="KeyV"',
                      'e.code==="KeyJ"', 'id="rpgMenu"', 'id="rpgHud"',
                      'localStorage.setItem("sinoMudoSave"', 'id="continue"'):
            self.assertIn(token, html)
        for token in ('data-a="wolf"', 'data-a="mist"', 'data-a="bat"', 'data-a="human"', 'data-a="menu"'):
            self.assertIn(token, html)

if __name__ == "__main__":
    unittest.main(verbosity=2)
