import pathlib
import unittest

ROOT=pathlib.Path(__file__).resolve().parents[1]
NAMES=("SM_GothicArchPortal","SM_GothicGrandStair","SM_GothicPillar","SM_MonumentalBell","SM_GothicWallSegment")
UE=ROOT/"Unreal/SinoMudoUE5/Content/SinoMudo/Meshes"
WEB=ROOT/"prototype/models"

class GothicAssetContracts(unittest.TestCase):
 def test_obj_and_mtl_have_uvs_and_normals_in_both_targets(self):
  for name in NAMES:
   for folder in (UE,WEB):
    obj=(folder/(name+".obj")).read_text(encoding="utf-8"); mtl=(folder/(name+".mtl")).read_text(encoding="utf-8")
    for token in ("mtllib","\nv ","\nvt ","\nvn ","\nf "): self.assertIn(token,obj)
    self.assertIn("newmtl Stone",mtl)
   self.assertEqual((UE/(name+".obj")).read_bytes(),(WEB/(name+".obj")).read_bytes())
 def test_generator_is_dependency_free(self):
  src=(ROOT/"tools/mesh_gen/build_gothic_objs.py").read_text(encoding="utf-8")
  self.assertIn("def export(",src); self.assertIn("for build in (arch,stair,pillar,bell,wall)",src)
  self.assertNotIn("bpy",src); self.assertNotIn("numpy",src)
 def test_unreal_mesh_paths_and_fallbacks(self):
  root=ROOT/"Unreal/SinoMudoUE5/Source/SinoMudo"
  src="".join((root/p).read_text(encoding="utf-8") for p in ("World/SinoMudoEastArsenalBlockout.cpp","World/SinoMudoFinalVaultBlockout.cpp","Acoustics/SinoMudoAcousticBell.cpp"))
  for name in NAMES: self.assertIn("/Game/SinoMudo/Meshes/"+name+"."+name,src)
  self.assertIn("if (StairMesh)",src); self.assertIn("FallbackAsset",src)
 def test_character_skeletal_slot_and_animation_class(self):
  root=ROOT/"Unreal/SinoMudoUE5/Source/SinoMudo/Character"
  h=(root/"SinoMudoCharacter.h").read_text(encoding="utf-8"); c=(root/"SinoMudoCharacter.cpp").read_text(encoding="utf-8")
  self.assertIn("ImportedCharacterMesh",h); self.assertIn("TSubclassOf<UAnimInstance>",h)
  self.assertIn("SetSkeletalMesh",c); self.assertIn("SetAnimInstanceClass",c); self.assertIn("SetHiddenInGame(true, true)",c)
 def test_unreal_editor_import_automation(self):
  script=(ROOT/"Unreal/SinoMudoUE5/Scripts/import_gothic_obj_assets.py").read_text(encoding="utf-8")
  self.assertIn("unreal.AssetImportTask()",script)
  self.assertIn('DESTINATION = "/Game/SinoMudo/Meshes"',script)
  self.assertIn("SINO_MUDO_FORCE_REIMPORT",script)
  for name in NAMES: self.assertIn('"'+name+'"',script)
  self.assertIn("isinstance(asset, unreal.StaticMesh)",script)
 def test_browser_obj_loader(self):
  html=(ROOT/"prototype/index.html").read_text(encoding="utf-8")
  self.assertIn("OBJLoader",html); self.assertIn("MTLLoader",html); self.assertIn("SM_GothicArchPortal.obj",html); self.assertIn("SM_MonumentalBell.obj",html)

if __name__=="__main__": unittest.main(verbosity=2)
