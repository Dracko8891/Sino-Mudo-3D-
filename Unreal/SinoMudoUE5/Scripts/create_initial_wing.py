import unreal

LEVEL_PATH = "/Game/Maps/L_SinoMudo_InitialWing"


def spawn_actor(actor_class, location, rotation, label):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        actor_class, location, rotation
    )
    if not actor:
        raise RuntimeError("Failed to spawn actor: " + label)
    actor.set_actor_label(label)
    return actor


def main():
    if unreal.EditorAssetLibrary.does_asset_exist(LEVEL_PATH):
        raise RuntimeError(
            "Target level already exists. Refusing to overwrite: " + LEVEL_PATH
        )

    if not unreal.EditorLevelLibrary.new_level(LEVEL_PATH):
        raise RuntimeError("Could not create level: " + LEVEL_PATH)

    blockout_class = unreal.load_class(
        None, "/Script/SinoMudo.SinoMudoBlockout"
    )
    if not blockout_class:
        raise RuntimeError(
            "SinoMudoBlockout class not found. Compile the C++ project first."
        )

    spawn_actor(
        blockout_class,
        unreal.Vector(0.0, 0.0, 0.0),
        unreal.Rotator(0.0, 0.0, 0.0),
        "SM_InitialWing_Blockout"
    )

    # The entrance is at +Y; the character faces into the wing (-Y).
    spawn_actor(
        unreal.PlayerStart,
        unreal.Vector(0.0, 900.0, 110.0),
        unreal.Rotator(0.0, -90.0, 0.0),
        "PlayerStart_Entrance"
    )

    spawn_actor(
        unreal.DirectionalLight,
        unreal.Vector(0.0, 0.0, 1200.0),
        unreal.Rotator(-35.0, -25.0, 0.0),
        "Lighting_Directional"
    )
    spawn_actor(
        unreal.SkyLight,
        unreal.Vector(0.0, 0.0, 900.0),
        unreal.Rotator(0.0, 0.0, 0.0),
        "Lighting_Sky"
    )

    if not unreal.EditorLevelLibrary.save_current_level():
        raise RuntimeError("Level was created but could not be saved.")

    unreal.log("Sino Mudo: initial wing generated at " + LEVEL_PATH)
    unreal.log("Press Play and validate entrance, galleries and 29 stair risers.")


main()
