import pathlib
import sys
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "kaggle_job"))
import pbr_generator


class PbrGeneratorContractTests(unittest.TestCase):
    def test_default_config_targets_three_project_materials(self):
        config = pbr_generator.validate_config({})
        self.assertEqual(config["resolution"], 1024)
        self.assertEqual(
            config["materials"],
            ["basalt_absorptive", "slate_conductive", "aged_copper"],
        )

    def test_resolution_is_bounded_to_supported_sizes(self):
        for resolution in (256, 512, 1024, 2048):
            self.assertEqual(
                pbr_generator.validate_config({"resolution": resolution})["resolution"],
                resolution,
            )
        with self.assertRaises(ValueError):
            pbr_generator.validate_config({"resolution": 4096})

    def test_unknown_material_is_rejected(self):
        with self.assertRaisesRegex(ValueError, "Material não registrado"):
            pbr_generator.validate_config({"materials": ["invented_material"]})

    def test_cuda_is_mandatory_and_vram_metrics_are_recorded(self):
        source = (ROOT / "kaggle_job" / "pbr_generator.py").read_text(encoding="utf-8")
        self.assertIn("torch.cuda.is_available()", source)
        self.assertIn('torch.device("cuda:0")', source)
        self.assertIn("torch.cuda.memory_allocated(device)", source)
        self.assertIn("torch.cuda.max_memory_allocated(device)", source)
        self.assertIn("torch.stack((ao, roughness, metallic)", source)
        self.assertIn("Six compact maps per material", source)
        self.assertIn("não executará fallback em CPU", source)

    def test_material_outputs_include_pbr_maps(self):
        source = (ROOT / "kaggle_job" / "pbr_generator.py").read_text(encoding="utf-8")
        for map_name in ("base_color", "normal", "height", "orm", "cavity", "emission"):
            self.assertIn(f'"{map_name}"', source)


if __name__ == "__main__":
    unittest.main(verbosity=2)
