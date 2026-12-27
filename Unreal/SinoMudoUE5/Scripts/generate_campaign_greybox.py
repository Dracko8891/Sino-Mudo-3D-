"""Generate non-destructive greybox maps for every authored campaign zone.
Run inside the UE 5.9 Editor after the project module is compiled.
Existing map assets are skipped; this script never overwrites a map.
Vertical/inverted profiles are visual blockout only, not gravity simulation.
Submerged profiles are room shells only, not fluid simulation.
"""
import json
from datetime import datetime, timezone
from pathlib import Path

import unreal

SCRIPT_DIR = Path(__file__).resolve().parent
REPO_ROOT = SCRIPT_DIR.parents[2]
PROJECT_DIR = Path(unreal.Paths.project_dir())
MANIFEST_PATH = REPO_ROOT / "world" / "campaign-zone-manifest.json"
MAP_FOLDER = "/Game/Maps/Campaign"
CUBE_PATH = "/Engine/BasicShapes/Cube.Cube"
ROOM_WIDTH = 1800.0
ROOM_DEPTH = 1400.0
ROOM_HEIGHT = 700.0
ROOM_SPACING = 2700.0
CORRIDOR_WIDTH = 600.0

def require(value, message):
    if not value:
        raise RuntimeError(message)
    return value

def spawn_cube(mesh, label, location, scale):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.StaticMeshActor, location, unreal.Rotator(0.0, 0.0, 0.0)
    )
    require(actor, "Could not spawn greybox cube: " + label)
    component = actor.get_component_by_class(unreal.StaticMeshComponent)
    require(component, "StaticMeshComponent missing on: " + label)
    component.set_static_mesh(mesh)
    component.set_collision_profile_name("BlockAll")
    component.set_mobility(unreal.ComponentMobility.STATIC)
    actor.set_actor_scale3d(scale)
    actor.set_actor_label(label)
    return actor

def spawn_marker(actor_class, label, location):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        actor_class, location, unreal.Rotator(0.0, 0.0, 0.0)
    )
    require(actor, "Could not spawn marker: " + label)
    actor.set_actor_label(label)
    return actor

def room_elevations(profile):
    profile = profile.lower()
    if "inverted" in profile:
        return [0.0, 300.0, 600.0, 300.0, 0.0]
    if any(token in profile for token in ("vertical", "stair", "tower", "observatory", "multi_level")):
        return [0.0, 0.0, 250.0, 500.0, 250.0]
    return [0.0, 0.0, 0.0, 0.0, 0.0]

def build_room(mesh, zone, room, index, elevation):
    x = index * ROOM_SPACING
    z = elevation
    width = 2000.0 if room["role"] == "boss_arena" else ROOM_WIDTH
    depth = 1800.0 if room["role"] == "boss_arena" else ROOM_DEPTH
    spawn_cube(mesh, room["id"] + "_Floor", unreal.Vector(x, 0.0, z - 15.0),
               unreal.Vector(width / 100.0, depth / 100.0, 0.30))
    wall_z = z + ROOM_HEIGHT / 2.0
    spawn_cube(mesh, room["id"] + "_NorthWall", unreal.Vector(x, depth / 2.0, wall_z),
               unreal.Vector(width / 100.0, 0.30, ROOM_HEIGHT / 100.0))
    spawn_cube(mesh, room["id"] + "_SouthWall", unreal.Vector(x, -depth / 2.0, wall_z),
               unreal.Vector(width / 100.0, 0.30, ROOM_HEIGHT / 100.0))
    segment_y = max(250.0, (depth - CORRIDOR_WIDTH) / 2.0)
    for side, sign in (("West", -1.0), ("East", 1.0)):
        if (side == "West" and index == 0) or (side == "East" and index == 4):
            continue
        for segment, y_sign in (("A", -1.0), ("B", 1.0)):
            spawn_cube(mesh, room["id"] + "_" + side + "Wall_" + segment,
                       unreal.Vector(x + sign * width / 2.0, y_sign * (CORRIDOR_WIDTH / 2.0 + segment_y / 2.0), wall_z),
                       unreal.Vector(0.30, segment_y / 100.0, ROOM_HEIGHT / 100.0))
    if room["role"] == "mechanism":
        spawn_marker(unreal.TargetPoint, "PuzzleMarker_" + zone["chapterId"],
                     unreal.Vector(x, 0.0, z + 30.0))
    if room["role"] == "boss_arena":
        spawn_marker(unreal.TargetPoint, "BossArenaMarker_" + zone["bossId"],
                     unreal.Vector(x, 0.0, z + 30.0))
        spawn_cube(mesh, "BossProxy_" + zone["bossId"],
                   unreal.Vector(x, 0.0, z + 120.0), unreal.Vector(1.2, 1.2, 2.4))

def build_corridor(mesh, zone, index, rooms, start_z, end_z):
    left_width = 2000.0 if rooms[index]["role"] == "boss_arena" else ROOM_WIDTH
    right_width = 2000.0 if rooms[index + 1]["role"] == "boss_arena" else ROOM_WIDTH
    start_x = index * ROOM_SPACING + left_width / 2.0
    end_x = (index + 1) * ROOM_SPACING - right_width / 2.0
    length = end_x - start_x
    x = (start_x + end_x) / 2.0
    mid_z = (start_z + end_z) / 2.0
    spawn_cube(mesh, zone["zoneId"] + "_Corridor_" + str(index + 1),
               unreal.Vector(x, 0.0, mid_z - 15.0),
               unreal.Vector(length / 100.0, CORRIDOR_WIDTH / 100.0, 0.30))
    if abs(end_z - start_z) >= 100.0:
        steps = 8
        step_length = length / steps
        for step in range(steps):
            alpha = (step + 1) / float(steps)
            step_z = start_z + (end_z - start_z) * alpha
            step_x = x - length / 2.0 + (step + 0.5) * step_length
            spawn_cube(mesh, zone["zoneId"] + "_TransitionStep_" + str(index + 1) + "_" + str(step + 1),
                       unreal.Vector(step_x, 0.0, step_z - 18.0),
                       unreal.Vector(step_length / 100.0, CORRIDOR_WIDTH / 100.0, 0.36))

def generate_zone(zone, cube_mesh, boss_class, boss_table):
    asset_path = zone["mapAsset"]
    if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
        unreal.log_warning("Skipping existing map; no overwrite: " + asset_path)
        return "skipped"
    require(unreal.EditorLevelLibrary.new_level(asset_path), "Could not create map: " + asset_path)
    elevations = room_elevations(zone["levelDesign"]["verticalProfile"])
    for index, room in enumerate(zone["rooms"]):
        build_room(cube_mesh, zone, room, index, elevations[index])
        if index < len(zone["rooms"]) - 1:
            build_corridor(cube_mesh, zone, index, zone["rooms"], elevations[index], elevations[index + 1])
    start_x = 0.0
    spawn_marker(unreal.PlayerStart, "PlayerStart_" + zone["chapterId"],
                 unreal.Vector(start_x, 0.0, elevations[0] + 110.0))
    if boss_class:
        boss = unreal.EditorLevelLibrary.spawn_actor_from_class(
            boss_class, unreal.Vector(ROOM_SPACING * 3.0, 0.0, elevations[3] + 100.0),
            unreal.Rotator(0.0, 0.0, 0.0)
        )
        if boss:
            boss.set_actor_label("BossData_" + zone["bossId"])
            boss.set_editor_property("boss_id", zone["bossId"])
            if boss_table:
                boss.set_editor_property("encounter_table", boss_table)
    require(unreal.EditorLevelLibrary.save_current_level(), "Could not save map: " + asset_path)
    unreal.log("Generated campaign greybox: " + asset_path)
    return "generated"

def main():
    require(MANIFEST_PATH.is_file(), "Campaign zone manifest not found: " + str(MANIFEST_PATH))
    manifest = json.loads(MANIFEST_PATH.read_text(encoding="utf-8"))
    cube_mesh = unreal.load_asset(CUBE_PATH)
    require(cube_mesh, "Engine cube mesh not found: " + CUBE_PATH)
    unreal.EditorAssetLibrary.make_directory(MAP_FOLDER)
    boss_class = unreal.load_class(None, "/Script/SinoMudo.SinoMudoBossBase")
    boss_table = unreal.EditorAssetLibrary.load_asset(
        "/Game/DataTables/CastleProgression/DT_SinoMudo_BossPhases"
    )
    if not boss_class:
        unreal.log_warning("Boss C++ class unavailable; generating arena markers and visual proxies only.")
    if not boss_table:
        unreal.log_warning("Boss DataTable not imported; boss actors will use their fallback phase configuration.")
    report = {"generated": [], "skipped": [], "failed": [], "generatedAtUtc": datetime_now_utc()}
    for zone in manifest["zones"]:
        try:
            result = generate_zone(zone, cube_mesh, boss_class, boss_table)
            report[result].append(zone["chapterId"])
        except Exception as exc:
            report["failed"].append({"chapterId": zone.get("chapterId", "unknown"), "error": str(exc)})
            unreal.log_error("Campaign map generation failed: " + str(exc))
            break
    report_dir = PROJECT_DIR / "Saved" / "CampaignGeneration"
    report_dir.mkdir(parents=True, exist_ok=True)
    report_path = report_dir / "campaign_generation_report.json"
    report_path.write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8")
    unreal.log("Campaign generation report: " + str(report_path))
    unreal.log("Generated=%d Skipped=%d Failed=%d" % (len(report["generated"]), len(report["skipped"]), len(report["failed"])))
    if report["failed"]:
        raise RuntimeError("Campaign map generation stopped after an error; inspect the report and Output Log.")

def datetime_now_utc():
    return datetime.now(timezone.utc).isoformat()

from datetime import datetime, timezone

if __name__ == "__main__":
    main()
