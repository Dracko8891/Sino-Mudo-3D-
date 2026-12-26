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

    checkpoint_class = unreal.load_class(
        None, "/Script/SinoMudo.SinoMudoCheckpoint"
    )
    if not checkpoint_class:
        raise RuntimeError(
            "SinoMudoCheckpoint class not found. Compile the C++ project first."
        )

    checkpoint = spawn_actor(
        checkpoint_class,
        unreal.Vector(-1000.0, 0.0, 150.0),
        unreal.Rotator(0.0, 0.0, 0.0),
        "Checkpoint_Library_Afinacao"
    )
    checkpoint.set_editor_property("checkpoint_id", "initial_wing_library")

    mechanism_class = unreal.load_class(
        None, "/Script/SinoMudo.SinoMudoResonanceMechanism"
    )
    if not mechanism_class:
        raise RuntimeError(
            "SinoMudoResonanceMechanism class not found. Compile the C++ project first."
        )

    mechanism = spawn_actor(
        mechanism_class,
        unreal.Vector(0.0, -800.0, 100.0),
        unreal.Rotator(0.0, 0.0, 0.0),
        "Mechanism_Chapel_EchoPattern"
    )
    mechanism.set_editor_property("mechanism_id", "chapel_echo_pattern")
    mechanism.set_editor_property("granted_ability_id", "echo_pulse")

    gate_class = unreal.load_class(
        None, "/Script/SinoMudo.SinoMudoGate"
    )
    if not gate_class:
        raise RuntimeError(
            "SinoMudoGate class not found. Compile the C++ project first."
        )

    gate = spawn_actor(
        gate_class,
        unreal.Vector(1400.0, 0.0, 650.0),
        unreal.Rotator(0.0, 0.0, 0.0),
        "Gate_EastGallery_Resonance"
    )
    gate.set_editor_property("gate_id", "east_gallery_resonance_gate")
    gate.set_editor_property("required_ability_id", "echo_pulse")
    gate.set_editor_property("shortcut_id", "east_gallery_service_route")
    gate.set_editor_property("is_unlocked", False)

    warden_class = unreal.load_class(
        None, "/Script/SinoMudo.SinoMudoWarden"
    )
    if not warden_class:
        raise RuntimeError(
            "SinoMudoWarden class not found. Compile the C++ project first."
        )

    spawn_actor(
        warden_class,
        unreal.Vector(1000.0, -450.0, 100.0),
        unreal.Rotator(0.0, 180.0, 0.0),
        "Warden_Arsenal_Training"
    )

    marker_class = unreal.load_class(
        None, "/Script/SinoMudo.SinoMudoResonanceMarker"
    )
    if not marker_class:
        raise RuntimeError(
            "SinoMudoResonanceMarker class not found. Compile the C++ project first."
        )

    marker = spawn_actor(
        marker_class,
        unreal.Vector(-1000.0, -800.0, 550.0),
        unreal.Rotator(0.0, 0.0, 0.0),
        "Marker_WestGallery_Echo"
    )
    marker.set_editor_property("marker_id", "west_gallery_echo")
    marker.set_editor_property("area_id", "gallery_west")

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
    unreal.log("Checkpoint placed in the west library with ID initial_wing_library.")
    unreal.log("Chapel mechanism grants echo_pulse; press Q to reveal nearby resonance markers.")
    unreal.log("The east gallery gate requires echo_pulse; investigate revealed markers with E.")
    unreal.log("The optional Arsenal Warden encounter uses LMB light, RMB heavy and Left Shift dodge.")
    unreal.log("Press Play and validate entrance, galleries, checkpoint and 29 stair risers.")


main()
