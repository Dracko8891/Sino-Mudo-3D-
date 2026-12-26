from __future__ import annotations
import json
import pathlib
import struct
import subprocess
import sys
import tempfile
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
GENERATOR = ROOT / "tools/asset_gen/build_equipment_assets.py"

class EquipmentAssetFactoryContract(unittest.TestCase):
    def test_deterministic_factory_generates_complete_asset_set(self):
        with tempfile.TemporaryDirectory() as temp:
            target = pathlib.Path(temp)
            result = subprocess.run(
                [sys.executable, str(GENERATOR), "--root", str(target)],
                check=True, capture_output=True, text=True,
            )
            report = json.loads(result.stdout)
            self.assertEqual(report["assets"], 21)
            ue = target / "Unreal/SinoMudoUE5/Content/SinoMudo"
            manifest = json.loads((ue / "UI/equipment_asset_manifest.json").read_text(encoding="utf-8"))
            self.assertEqual(len(manifest["assets"]), 21)
            self.assertEqual(len({item["asset"] for item in manifest["assets"]}), 21)
            for item in manifest["assets"]:
                name = item["asset"]
                for folder in (ue / "Meshes/Equipment", target / "prototype/models/equipment"):
                    obj = folder / (name + ".obj")
                    mtl = folder / (name + ".mtl")
                    self.assertTrue(obj.is_file(), str(obj))
                    self.assertTrue(mtl.is_file(), str(mtl))
                    content = obj.read_text(encoding="utf-8")
                    self.assertIn("mtllib " + name + ".mtl", content)
                    self.assertIn("\nv ", content)
                    self.assertIn("\nf ", content)
                for folder in (ue / "UI/Icons", target / "prototype/icons"):
                    data = (folder / (name + ".png")).read_bytes()
                    self.assertEqual(data[:8], b"\x89PNG\r\n\x1a\n")
                    width, height, depth, color_type = struct.unpack(">IIBB", data[16:26])
                    self.assertEqual((width, height, depth, color_type), (128, 128, 8, 6))
            self.assertEqual(len(list((ue / "Meshes/Equipment").glob("*.obj"))), 21)
            self.assertEqual(len(list((ue / "UI/Icons").glob("*.png"))), 21)

if __name__ == "__main__":
    unittest.main()
