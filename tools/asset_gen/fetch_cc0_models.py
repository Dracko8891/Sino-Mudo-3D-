#!/usr/bin/env python3
"""Fetch allowlisted CC0 environment props from the ToxSam public registry.

Default mode is dry-run. Pass --download to write validated GLB/OBJ files.
The allowlist is intentionally limited to environment props.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path
from urllib.error import HTTPError, URLError
from urllib.parse import urlparse
from urllib.request import Request, urlopen

REGISTRY_URL = "https://raw.githubusercontent.com/ToxSam/open-source-3D-assets/main/data/projects.json"
ASSET_INDEX_BASE = "https://raw.githubusercontent.com/ToxSam/open-source-3D-assets/main/data/"
MODEL_HOST = "raw.githubusercontent.com"
MODEL_PATH_PREFIX = "/ToxSam/cc0-models-Polygonal-Mind/main/projects/"
ALLOWED_PROJECTS = {"pm-medieval-fair", "pm-ca-world"}
ALLOWED_NAMES = {
    "Barrel", "Booth_Food01", "Booth_Food02", "Cart", "CenterPlatform",
    "Bench_01", "Bench_02", "Bench_03", "Carpet_01", "Carpet_02",
    "Column_01", "Column_Base_01",
}
ALLOWED_CATEGORIES = {"architecture", "container", "decoration", "furniture", "structure", "vehicle"}
MAX_FILE_BYTES = 64 * 1024 * 1024


class AssetFetchError(RuntimeError):
    """Registry/model validation or download failure."""


def _read_json(url: str):
    request = Request(url, headers={"User-Agent": "SinoMudo-CC0-Asset-Fetcher/1.0"})
    try:
        with urlopen(request, timeout=30) as response:
            return json.loads(response.read().decode("utf-8"))
    except (HTTPError, URLError, TimeoutError, UnicodeDecodeError, json.JSONDecodeError) as exc:
        raise AssetFetchError("Falha ao consultar registro remoto") from exc


def _attributes(asset: dict) -> dict[str, str]:
    result = {}
    for item in asset.get("metadata", {}).get("attributes", []):
        key = str(item.get("trait_type", "")).strip().lower()
        value = str(item.get("value", "")).strip().lower()
        if key and value:
            result[key] = value
    return result


def is_allowed_asset(asset: dict, cc0_projects: set[str]) -> bool:
    if not isinstance(asset, dict):
        return False
    project_id = asset.get("project_id")
    if project_id not in ALLOWED_PROJECTS or project_id not in cc0_projects:
        return False
    if asset.get("is_public") is not True or asset.get("is_draft") is not False:
        return False
    if asset.get("name") not in ALLOWED_NAMES:
        return False
    if str(asset.get("format", "")).upper() not in {"GLB", "OBJ"}:
        return False
    if _attributes(asset).get("category", "") not in ALLOWED_CATEGORIES:
        return False
    url = urlparse(str(asset.get("model_file_url", "")))
    return (
        url.scheme == "https"
        and url.netloc == MODEL_HOST
        and url.path.startswith(MODEL_PATH_PREFIX)
        and Path(url.path).suffix.lower() in {".glb", ".obj"}
    )


def select_assets(projects: list[dict], collections: dict[str, list[dict]]) -> list[dict]:
    cc0_projects = {
        item.get("id") for item in projects
        if item.get("is_public") is True and str(item.get("license", "")).upper() == "CC0"
    }
    selected = []
    for project_id in sorted(ALLOWED_PROJECTS):
        selected.extend(
            item for item in collections.get(project_id, [])
            if is_allowed_asset(item, cc0_projects)
        )
    return sorted(selected, key=lambda item: (item["project_id"], item["name"]))


def load_registry():
    projects = _read_json(REGISTRY_URL)
    project_map = {item["id"]: item for item in projects if item.get("id") in ALLOWED_PROJECTS}
    collections = {}
    for project_id, project in project_map.items():
        if str(project.get("license", "")).upper() != "CC0":
            continue
        data_file = project.get("asset_data_file")
        if not data_file or not re.fullmatch(r"assets/[a-z0-9-]+\.json", data_file):
            raise AssetFetchError("Caminho de metadados inválido no registro")
        collections[project_id] = _read_json(ASSET_INDEX_BASE + data_file)
    return projects, collections


def download_asset(asset: dict, cc0_projects: set[str], output_dir: Path) -> Path:
    if not is_allowed_asset(asset, cc0_projects):
        raise AssetFetchError("Asset não passou pela validação CC0/allowlist")
    url = asset["model_file_url"]
    filename = re.sub(r"[^A-Za-z0-9_.-]", "_", asset["name"]) + Path(urlparse(url).path).suffix.lower()
    output_dir.mkdir(parents=True, exist_ok=True)
    destination = output_dir / filename
    if destination.exists():
        return destination
    request = Request(url, headers={"User-Agent": "SinoMudo-CC0-Asset-Fetcher/1.0"})
    try:
        with urlopen(request, timeout=60) as response:
            declared = int(response.headers.get("Content-Length", "0") or 0)
            if declared > MAX_FILE_BYTES:
                raise AssetFetchError("Arquivo excede o limite de tamanho")
            payload = response.read(MAX_FILE_BYTES + 1)
    except (HTTPError, URLError, TimeoutError) as exc:
        raise AssetFetchError("Falha no download do modelo") from exc
    if not payload or len(payload) > MAX_FILE_BYTES:
        raise AssetFetchError("Tamanho de arquivo inválido")
    if destination.suffix == ".glb" and payload[:4] != b"glTF":
        raise AssetFetchError("Assinatura GLB inválida")
    if destination.suffix == ".obj" and b"\x00" in payload[:4096]:
        raise AssetFetchError("Arquivo OBJ contém bytes nulos")
    temporary = destination.with_suffix(destination.suffix + ".part")
    temporary.write_bytes(payload)
    temporary.replace(destination)
    return destination


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--download", action="store_true", help="grava os modelos após validar os metadados")
    parser.add_argument("--output-dir", type=Path, default=Path("Unreal/SinoMudoUE5/Content/SinoMudo/Meshes/Environment"))
    parser.add_argument("--max-items", type=int, default=12)
    args = parser.parse_args(argv)
    if not 1 <= args.max_items <= len(ALLOWED_NAMES):
        parser.error("--max-items fora do intervalo permitido")
    try:
        projects, collections = load_registry()
        selected = select_assets(projects, collections)[:args.max_items]
        if not selected:
            raise AssetFetchError("Nenhum modelo de ambiente CC0 permitido foi encontrado")
        cc0_projects = {
            item.get("id") for item in projects
            if item.get("is_public") is True and str(item.get("license", "")).upper() == "CC0"
        }
        for asset in selected:
            if args.download:
                path = download_asset(asset, cc0_projects, args.output_dir)
                print(f"OK {asset['name']} -> {path}")
            else:
                print(f"DRY-RUN {asset['name']} | {asset['format']} | {asset['model_file_url']}")
        print(f"{len(selected)} modelo(s) {'baixado(s)' if args.download else 'selecionado(s) em dry-run'}.")
        return 0
    except AssetFetchError as exc:
        print(f"ERRO: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
