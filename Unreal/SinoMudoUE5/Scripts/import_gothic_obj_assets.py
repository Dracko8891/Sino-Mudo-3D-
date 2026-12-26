"""Import the five generated Gothic OBJ meshes into /Game/SinoMudo/Meshes/.

Run inside Unreal Editor 5.9 Python console:
    py "ABSOLUTE_PATH_TO_REPO/Unreal/SinoMudoUE5/Scripts/import_gothic_obj_assets.py"

Set SINO_MUDO_FORCE_REIMPORT=1 in the editor process to replace existing assets.
Existing assets are otherwise preserved. OBJ/MTL are source files; this script
creates editor-managed .uasset files. It does not compile C++ or launch Unreal.
"""
from __future__ import annotations

import json
import os
from pathlib import Path
import traceback

import unreal

PROJECT_DIR = Path(unreal.Paths.project_dir()).resolve()
SOURCE_DIR = PROJECT_DIR / "Content" / "SinoMudo" / "Meshes"
DESTINATION = "/Game/SinoMudo/Meshes"
NAMES = (
    "SM_GothicArchPortal",
    "SM_GothicGrandStair",
    "SM_GothicPillar",
    "SM_MonumentalBell",
    "SM_GothicWallSegment",
)
FORCE_REIMPORT = os.environ.get("SINO_MUDO_FORCE_REIMPORT", "").strip() == "1"


def log(message: str) -> None:
    unreal.log("[SinoMudo Gothic Import] " + message)


def main() -> int:
    report = {
        "project_dir": str(PROJECT_DIR),
        "source_dir": str(SOURCE_DIR),
        "destination": DESTINATION,
        "force_reimport": FORCE_REIMPORT,
        "imported": [],
        "skipped_existing": [],
        "errors": [],
    }
    if not SOURCE_DIR.is_dir():
        raise RuntimeError("OBJ source folder does not exist: {}".format(SOURCE_DIR))

    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    tasks = []
    expected_assets = []

    for name in NAMES:
        obj_path = SOURCE_DIR / (name + ".obj")
        mtl_path = SOURCE_DIR / (name + ".mtl")
        asset_path = DESTINATION + "/" + name + "." + name
        if not obj_path.is_file():
            report["errors"].append("Missing OBJ: {}".format(obj_path))
            continue
        if not mtl_path.is_file():
            report["errors"].append("Missing MTL sidecar: {}".format(mtl_path))
            continue

        if unreal.EditorAssetLibrary.does_asset_exist(asset_path) and not FORCE_REIMPORT:
            report["skipped_existing"].append(asset_path)
            expected_assets.append((name, asset_path))
            log("Preserving existing asset: " + asset_path)
            continue

        task = unreal.AssetImportTask()
        task.filename = str(obj_path)
        task.destination_path = DESTINATION
        task.destination_name = name
        task.automated = True
        task.replace_existing = FORCE_REIMPORT
        task.save = True
        task.replace_existing_settings = FORCE_REIMPORT
        tasks.append((name, task, asset_path))
        expected_assets.append((name, asset_path))

    if tasks:
        unreal.EditorAssetLibrary.make_directory(DESTINATION)
        asset_tools.import_asset_tasks([entry[1] for entry in tasks])
        for name, task, asset_path in tasks:
            imported_paths = list(task.imported_object_paths or [])
            if not imported_paths and unreal.EditorAssetLibrary.does_asset_exist(asset_path):
                imported_paths = [asset_path]
            if asset_path not in imported_paths:
                # Importers may return the asset path with a different object suffix.
                matching = [p for p in imported_paths if p.rsplit("/", 1)[-1].split(".", 1)[0] == name]
                if matching:
                    asset_path = matching[0]
            if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
                asset = unreal.EditorAssetLibrary.load_asset(asset_path)
                if isinstance(asset, unreal.StaticMesh):
                    report["imported"].append(asset_path)
                    log("Imported StaticMesh: " + asset_path)
                else:
                    report["errors"].append("Imported object is not a StaticMesh: {}".format(asset_path))
            else:
                report["errors"].append(
                    "Import did not create expected asset for {}. Returned: {}".format(name, imported_paths)
                )

    for name, asset_path in expected_assets:
        if asset_path in report["skipped_existing"] or asset_path in report["imported"]:
            continue
        if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
            asset = unreal.EditorAssetLibrary.load_asset(asset_path)
            if isinstance(asset, unreal.StaticMesh):
                report["imported"].append(asset_path)
            else:
                report["errors"].append("Asset exists but is not StaticMesh: " + asset_path)

    report_path = PROJECT_DIR / "Saved" / "Logs" / "GothicAssetImportReport.json"
    report_path.parent.mkdir(parents=True, exist_ok=True)
    report_path.write_text(json.dumps(report, indent=2), encoding="utf-8")

    log("Imported: {}; preserved: {}; errors: {}".format(
        len(report["imported"]), len(report["skipped_existing"]), len(report["errors"])
    ))
    log("Report: " + str(report_path))
    if report["errors"]:
        for error in report["errors"]:
            unreal.log_error("[SinoMudo Gothic Import] " + error)
        return 1
    if len(report["imported"]) + len(report["skipped_existing"]) != len(NAMES):
        unreal.log_error("[SinoMudo Gothic Import] Not all five meshes were verified.")
        return 1
    return 0


try:
    RESULT = main()
    if RESULT == 0:
        log("SUCCESS: all five StaticMesh assets are present.")
    else:
        log("FAILED: inspect GothicAssetImportReport.json.")
except Exception:
    unreal.log_error("[SinoMudo Gothic Import] " + traceback.format_exc())
    raise
