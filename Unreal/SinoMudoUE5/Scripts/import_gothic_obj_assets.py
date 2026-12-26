"""Import all Sino Mudo Gothic and equipment OBJ meshes plus UI PNG icons.
Run in Unreal Editor 5.9 Python console:
py "ABSOLUTE_PATH_TO_REPO/Unreal/SinoMudoUE5/Scripts/import_gothic_obj_assets.py"
Set SINO_MUDO_FORCE_REIMPORT=1 to replace existing assets; default preserves them.
"""
from __future__ import annotations
import json, os, traceback
from pathlib import Path
import unreal

PROJECT_DIR=Path(unreal.Paths.project_dir()).resolve()
CONTENT=PROJECT_DIR/"Content"/"SinoMudo"
FORCE=os.environ.get("SINO_MUDO_FORCE_REIMPORT","").strip()=="1"
DESTINATION = "/Game/SinoMudo/Meshes"
GOTHIC_MESH_NAMES = ("SM_GothicArchPortal", "SM_GothicGrandStair", "SM_GothicPillar", "SM_MonumentalBell", "SM_GothicWallSegment")

def log(message): unreal.log("[SinoMudo Asset Import] "+message)

def import_tasks(files,destination,kind,report):
    tasks=[]
    for source in sorted(files):
        name=source.stem
        asset_path=destination+"/"+name+"."+name
        if unreal.EditorAssetLibrary.does_asset_exist(asset_path) and not FORCE:
            report["preserved"].append(asset_path); continue
        task=unreal.AssetImportTask()
        task.filename=str(source); task.destination_path=destination; task.destination_name=name
        task.automated=True; task.replace_existing=FORCE; task.save=True
        if kind=="mesh":
            task.replace_existing_settings=FORCE
        tasks.append((source,asset_path,task))
    if tasks:
        unreal.EditorAssetLibrary.make_directory(destination)
        unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([x[2] for x in tasks])
    for source,asset_path,task in tasks:
        paths=list(task.imported_object_paths or [])
        match=next((p for p in paths if p.rsplit("/",1)[-1].split(".",1)[0]==source.stem),asset_path)
        if not unreal.EditorAssetLibrary.does_asset_exist(match):
            report["errors"].append("No asset created for "+str(source)); continue
        asset=unreal.EditorAssetLibrary.load_asset(match)
        if (kind=="mesh" and isinstance(asset, unreal.StaticMesh)) or (kind=="texture" and isinstance(asset, unreal.Texture2D)): report["imported"].append(match)
        else: report["errors"].append("Unexpected asset type at "+match)

def main():
    report={"imported":[],"preserved":[],"errors":[],"force_reimport":FORCE}
    gothic=CONTENT/"Meshes"
    equipment=gothic/"Equipment"
    import_tasks([gothic/(name+".obj") for name in GOTHIC_MESH_NAMES if (gothic/(name+".obj")).is_file()],DESTINATION,"mesh",report)
    import_tasks(equipment.glob("*.obj"),"/Game/SinoMudo/Meshes/Equipment","mesh",report)
    import_tasks((CONTENT/"UI"/"Icons").glob("*.png"),"/Game/SinoMudo/UI/Icons","texture",report)
    out=PROJECT_DIR/"Saved"/"Logs"/"SinoMudoAssetImportReport.json"
    out.parent.mkdir(parents=True,exist_ok=True); out.write_text(json.dumps(report,indent=2),encoding="utf-8")
    log("Imported {} assets; preserved {}; errors {}.".format(len(report["imported"]),len(report["preserved"]),len(report["errors"])))
    if report["errors"]:
        for error in report["errors"]: unreal.log_error("[SinoMudo Asset Import] "+error)
        return 1
    return 0

try:
    RESULT=main()
    if RESULT: raise RuntimeError("Import failed; inspect Saved/Logs/SinoMudoAssetImportReport.json")
except Exception:
    unreal.log_error("[SinoMudo Asset Import] "+traceback.format_exc())
    raise
