import pathlib
import re
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
HTML = (ROOT / "prototype/index.html").read_text(encoding="utf-8")


class WebCombatContractTests(unittest.TestCase):
    def test_visible_sword_and_slash_effect(self):
        self.assertIn('const sword=new THREE.Group()', HTML)
        self.assertIn('const slash=new THREE.Mesh', HTML)
        self.assertIn('if(e.code==="KeyJ")attack()', HTML)
        self.assertIn('function attack(){', HTML)

    def test_magic_projectiles_and_form_skills(self):
        self.assertIn('function spawnProjectile(', HTML)
        self.assertIn('function formSkill(skill)', HTML)
        self.assertIn('combatProjectiles.push(', HTML)
        self.assertIn('if(e.code==="KeyF")formSkill(', HTML)

    def test_enemy_health_and_combat_ai(self):
        self.assertIn('function makeBar(', HTML)
        self.assertIn('function updateCombatAI(dt)', HTML)
        self.assertIn('takeDamage(7)', HTML)
        self.assertIn('e.hpBar.sprite', HTML)

    def test_two_phase_final_boss(self):
        self.assertIn('const boss={group:bossGroup,hp:420,maxHp:420,phase:1', HTML)
        self.assertIn('boss.phase=2', HTML)
        self.assertIn('FASE II · ENFURECIDO', HTML)
        self.assertIn('function damageBoss(amount)', HTML)

    def test_room_exploration_progress_is_saved_and_bounded(self):
        self.assertIn('const roomWeights=', HTML)
        self.assertIn('"Câmara do Sino Final":40.1', HTML)
        self.assertIn('discoveredRooms.add(room)', HTML)
        self.assertIn('discoveredRooms:[...discoveredRooms]', HTML)
        self.assertIn('pct.toFixed(1)', HTML)
        weights = [float(v) for v in re.findall(r':([0-9]+\\.[0-9]+)', HTML.split('const roomWeights=', 1)[1].split('};', 1)[0])]
        self.assertAlmostEqual(sum(weights), 200.6, places=6)

    def test_inventory_png_references_exist(self):
        paths = set(re.findall(r'src="(icons/[^"]+\\.png)"', HTML))
        self.assertGreaterEqual(len(paths), 15)
        for relative in paths:
            self.assertTrue((ROOT / "prototype" / relative).is_file(), relative)


if __name__ == "__main__":
    unittest.main(verbosity=2)
