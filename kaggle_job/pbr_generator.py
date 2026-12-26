from __future__ import annotations

import hashlib
import json
import time
from pathlib import Path
from typing import Any


MATERIALS = {
    "basalt_absorptive": {"base_rgb": (32, 39, 42), "kind": "basalt"},
    "slate_conductive": {"base_rgb": (64, 84, 90), "kind": "slate"},
    "aged_copper": {"base_rgb": (49, 91, 86), "kind": "copper"},
}
ALLOWED_RESOLUTIONS = {256, 512, 1024, 2048}


def validate_config(inputs: dict[str, Any]) -> dict[str, Any]:
    resolution = int(inputs.get("resolution", 1024))
    if resolution not in ALLOWED_RESOLUTIONS:
        raise ValueError("resolution precisa ser 256, 512, 1024 ou 2048.")
    materials = inputs.get("materials", list(MATERIALS))
    if not isinstance(materials, list) or not materials:
        raise ValueError("materials precisa ser uma lista não vazia.")
    if any(not isinstance(name, str) for name in materials):
        raise ValueError("cada material precisa ser um identificador textual.")
    if len(materials) != len(set(materials)):
        raise ValueError("materials não pode conter duplicatas.")
    unknown = sorted(set(materials) - set(MATERIALS))
    if unknown:
        raise ValueError("Material não registrado: " + ", ".join(unknown))
    seed = int(inputs.get("seed", 260126))
    if not 0 <= seed <= 2**31 - 1:
        raise ValueError("seed fora do intervalo permitido.")
    return {"resolution": resolution, "materials": materials, "seed": seed}


def _periodic_noise(torch, x, y, generator, octaves: int = 5):
    total = torch.zeros_like(x)
    weight_sum = 0.0
    for octave in range(octaves):
        weight = 0.5 ** octave
        upper = 2 ** (octave + 2)
        fx = torch.randint(1, upper + 1, (), device=x.device, generator=generator).float()
        fy = torch.randint(1, upper + 1, (), device=x.device, generator=generator).float()
        phase = torch.rand((), device=x.device, generator=generator) * (2.0 * torch.pi)
        total = total + torch.sin((2.0 * torch.pi) * (fx * x + fy * y) + phase) * weight
        weight_sum += weight
    return total / weight_sum


def _to_uint8(tensor):
    return tensor.detach().clamp(0.0, 1.0).mul(255.0).round().to(dtype=__import__("torch").uint8).cpu().numpy()


def _save_png(image_tensor, path: Path, mode: str) -> None:
    from PIL import Image
    Image.fromarray(_to_uint8(image_tensor), mode=mode).save(path, format="PNG", optimize=True)


def _material_maps(torch, functional, kind: str, base_rgb: tuple[int, int, int], x, y, generator):
    coarse = _periodic_noise(torch, x, y, generator, 5)
    medium = _periodic_noise(torch, x, y, generator, 6)
    fine = _periodic_noise(torch, x, y, generator, 7)

    if kind == "basalt":
        pits = torch.relu((medium * 0.8 + fine * 0.55) - 0.58)
        height = (0.50 + 0.105 * coarse + 0.045 * medium - 0.12 * pits).clamp(0.0, 1.0)
        roughness = (0.84 + 0.06 * fine - 0.025 * coarse).clamp(0.0, 1.0)
        factor = (0.91 + 0.12 * coarse + 0.035 * fine).clamp(0.68, 1.18)
        strength = 7.0
        metallic = torch.zeros_like(height)
    elif kind == "slate":
        grooves = torch.sin((2.0 * torch.pi) * (9.0 * x + 1.7 * torch.sin((2.0 * torch.pi) * 2.0 * y)))
        height = (0.50 + 0.075 * coarse + 0.035 * medium + 0.055 * grooves).clamp(0.0, 1.0)
        roughness = (0.68 + 0.08 * fine + 0.035 * grooves.abs()).clamp(0.0, 1.0)
        factor = (0.94 + 0.09 * coarse + 0.035 * grooves).clamp(0.72, 1.16)
        strength = 5.5
        metallic = torch.zeros_like(height)
    else:
        oxidation = torch.sigmoid(3.2 * coarse + 1.4 * medium)
        copper = torch.tensor((0.43, 0.32, 0.20), device=x.device).view(3, 1, 1)
        patina = torch.tensor((0.19, 0.36, 0.34), device=x.device).view(3, 1, 1)
        height = (0.48 + 0.075 * coarse + 0.045 * fine + 0.035 * oxidation).clamp(0.0, 1.0)
        roughness = (0.61 + 0.17 * oxidation + 0.045 * fine).clamp(0.0, 1.0)
        color = copper * (1.0 - oxidation.unsqueeze(0) * 0.82) + patina * (oxidation.unsqueeze(0) * 0.82)
        color = color * (0.94 + 0.07 * fine).unsqueeze(0)
        strength = 5.0
        metallic = (0.72 * (1.0 - oxidation) + 0.08 * oxidation).clamp(0.0, 1.0)

    if kind != "copper":
        base = torch.tensor(base_rgb, device=x.device, dtype=torch.float32).view(3, 1, 1) / 255.0
        color = (base * factor.unsqueeze(0)).clamp(0.0, 1.0)

    dx = (torch.roll(height, -1, dims=1) - torch.roll(height, 1, dims=1)) * 0.5
    dy = (torch.roll(height, -1, dims=0) - torch.roll(height, 1, dims=0)) * 0.5
    nx = -dx * strength
    ny = -dy * strength
    nz = torch.ones_like(height)
    normal = torch.stack((nx, ny, nz), dim=0)
    normal = functional.normalize(normal, p=2.0, dim=0)
    normal = (normal + 1.0) * 0.5

    padded = functional.pad(height.unsqueeze(0).unsqueeze(0), (2, 2, 2, 2), mode="circular")
    local_mean = functional.avg_pool2d(padded, kernel_size=5, stride=1)[0, 0]
    ao = (0.96 - torch.relu(local_mean - height) * 3.5).clamp(0.0, 1.0)

    orm = torch.stack((ao, roughness, metallic), dim=0).permute(1, 2, 0)
    cavity = ao
    if kind == "slate":
        emission = torch.stack((grooves.abs() * 0.015, grooves.abs() * 0.055, grooves.abs() * 0.075), dim=0).permute(1, 2, 0)
    elif kind == "copper":
        emission = torch.stack((oxidation * 0.018, oxidation * 0.055, oxidation * 0.048), dim=0).permute(1, 2, 0)
    else:
        emission = torch.zeros_like(color).permute(1, 2, 0)

    # Six compact maps per material. ORM packs AO, roughness and metallic into RGB.
    return {
        "base_color": color.permute(1, 2, 0),
        "normal": normal.permute(1, 2, 0),
        "height": height,
        "orm": orm,
        "cavity": cavity,
        "emission": emission,
    }


def generate_material_set(
    config: dict[str, Any],
    output_dir: Path,
    deadline: float,
) -> tuple[list[dict[str, Any]], dict[str, Any]]:
    try:
        import torch
        import torch.nn.functional as functional
        from PIL import Image  # noqa: F401
    except ImportError as exc:
        raise RuntimeError("PyTorch e Pillow precisam estar disponíveis no kernel Kaggle.") from exc

    if not torch.cuda.is_available():
        raise RuntimeError("CUDA indisponível: o worker exige GPU real e não executará fallback em CPU.")

    device = torch.device("cuda:0")
    torch.cuda.set_device(device)
    torch.cuda.reset_peak_memory_stats(device)
    generator = torch.Generator(device=device).manual_seed(config["seed"])
    resolution = config["resolution"]

    axis = torch.arange(resolution, device=device, dtype=torch.float32) / float(resolution)
    y, x = torch.meshgrid(axis, axis, indexing="ij")
    output_dir.mkdir(parents=True, exist_ok=True)

    files: list[dict[str, Any]] = []
    manifest: dict[str, Any] = {
        "generator": "sino-mudo-cuda-pbr-v1",
        "device": torch.cuda.get_device_name(device),
        "resolution": resolution,
        "seed": config["seed"],
        "tileable": True,
        "materials": {},
    }

    for material_name in config["materials"]:
        if time.monotonic() >= deadline:
            raise TimeoutError("Tempo limite atingido antes de concluir todos os materiais.")
        definition = MATERIALS[material_name]
        maps = _material_maps(torch, functional, definition["kind"], definition["base_rgb"], x, y, generator)
        material_dir = output_dir / material_name
        material_dir.mkdir(parents=True, exist_ok=True)
        manifest["materials"][material_name] = {}

        for map_name, tensor in maps.items():
            if time.monotonic() >= deadline:
                raise TimeoutError("Tempo limite atingido durante a gravação dos mapas PBR.")
            target = material_dir / f"{map_name}.png"
            mode = "RGB" if tensor.ndim == 3 else "L"
            _save_png(tensor, target, mode)
            digest = hashlib.sha256(target.read_bytes()).hexdigest()
            record = {
                "material": material_name,
                "map": map_name,
                "path": str(target),
                "width": resolution,
                "height": resolution,
                "bytes": target.stat().st_size,
                "sha256": digest,
            }
            files.append(record)
            manifest["materials"][material_name][map_name] = {
                "path": str(target),
                "sha256": digest,
                "bytes": target.stat().st_size,
            }

    torch.cuda.synchronize(device)
    manifest_path = output_dir / "manifest.json"
    manifest_path.write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    metrics = {
        "materials_generated": len(config["materials"]),
        "resolution": resolution,
        "output_files": len(files),
        "cuda_device": torch.cuda.get_device_name(device),
        "cuda_memory_allocated_bytes": int(torch.cuda.memory_allocated(device)),
        "cuda_max_memory_allocated_bytes": int(torch.cuda.max_memory_allocated(device)),
    }
    return files, metrics
