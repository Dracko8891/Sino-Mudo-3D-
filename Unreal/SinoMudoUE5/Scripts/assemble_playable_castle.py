"""Assemble Sino Mudo castle actors in the currently open Unreal Editor level.

Run from the Editor Python console. Never creates/replaces a level; preflights
native classes, rejects duplicate labels, and rolls back spawned actors on error.
"""
from __future__ import annotations

import unreal

PLACEMENTS = (
    ("/Script/SinoMudo.SinoMudoEastArsenalBlockout", (0.0, 0.0, 0.0), (0.0, 0.0, 0.0), "SM_EastArsenal_Blockout"),
    ("/Script/SinoMudo.SinoMudoFinalVaultBlockout", (0.0, 5200.0, -300.0), (0.0, 0.0, 0.0), "SM_FinalVault_Blockout"),
    ("/Script/SinoMudo.SinoMudoFinalBellEncounter", (0.0, 6200.0, -250.0), (0.0, 0.0, 0.0), "SM_FinalBell_Encounter"),
    ("/Script/NavigationSystem.NavMeshBoundsVolume", (0.0, 3100.0, 0.0), (0.0, 0.0, 0.0), "SM_Castle_NavMeshBounds"),
    ("/Script/Engine.DirectionalLight", (0.0, 2600.0, 1800.0), (-38.0, -32.0, 0.0), "SM_Castle_Moonlight"),
    ("/Script/Engine.ExponentialHeightFog", (0.0, 2600.0, 0.0), (0.0, 0.0, 0.0), "SM_Castle_AtmosphericFog"),
)
GAME_MODE_PATH = "/Script/SinoMudo.SinoMudoGameMode"


def _load_required_classes():
    loaded = {}
    for class_path, _location, _rotation, label in PLACEMENTS:
        actor_class = unreal.load_class(None, class_path)
        if not actor_class:
            raise RuntimeError("Classe nativa indisponível: {}. Compile localmente e reabra o Editor.".format(class_path))
        loaded[label] = actor_class
    game_mode_class = unreal.load_class(None, GAME_MODE_PATH)
    if not game_mode_class:
        raise RuntimeError("SinoMudoGameMode não encontrado: " + GAME_MODE_PATH)
    return loaded, game_mode_class


def _existing_labels():
    labels = set()
    for actor in unreal.EditorLevelLibrary.get_all_level_actors():
        try:
            labels.add(actor.get_actor_label())
        except Exception:
            continue
    return labels


def _spawn(actor_class, location, rotation, label):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        actor_class, unreal.Vector(*location), unreal.Rotator(*rotation)
    )
    if not actor:
        raise RuntimeError("Falha ao criar ator: " + label)
    actor.set_actor_label(label)
    return actor


def _component(actor, component_class, label):
    component = actor.get_component_by_class(component_class)
    if not component:
        raise RuntimeError("Componente {} ausente em {}".format(component_class, label))
    return component


def assemble():
    world = unreal.EditorLevelLibrary.get_editor_world()
    if not world:
        raise RuntimeError("Nenhum nível/editor world está aberto.")
    world_settings = world.get_world_settings()
    if not world_settings:
        raise RuntimeError("Não foi possível obter WorldSettings do nível atual.")

    classes, game_mode_class = _load_required_classes()
    duplicates = sorted(_existing_labels().intersection(item[3] for item in PLACEMENTS))
    if duplicates:
        raise RuntimeError("Montagem cancelada: labels já existentes: " + ", ".join(duplicates))

    spawned = []
    previous_game_mode = world_settings.get_editor_property("default_game_mode")
    try:
        for _class_path, location, rotation, label in PLACEMENTS:
            actor = _spawn(classes[label], location, rotation, label)
            spawned.append(actor)

            if label == "SM_Castle_NavMeshBounds":
                actor.set_actor_scale3d(unreal.Vector(35.0, 35.0, 8.0))
            elif label == "SM_Castle_Moonlight":
                light = _component(actor, unreal.DirectionalLightComponent, label)
                light.set_editor_property("intensity", 3.0)
                light.set_editor_property("cast_shadows", True)
                light.set_editor_property("light_color", unreal.LinearColor(0.48, 0.58, 0.82, 1.0))
            elif label == "SM_Castle_AtmosphericFog":
                fog = _component(actor, unreal.ExponentialHeightFogComponent, label)
                fog.set_editor_property("fog_density", 0.018)
                fog.set_editor_property("fog_height_falloff", 0.22)
                fog.set_editor_property("fog_inscattering_color", unreal.LinearColor(0.16, 0.20, 0.32, 1.0))

        world_settings.set_editor_property("default_game_mode", game_mode_class)
        if not unreal.EditorLevelLibrary.save_current_level():
            raise RuntimeError("A montagem foi criada, mas o nível não pôde ser salvo.")
    except Exception:
        for actor in reversed(spawned):
            if actor:
                unreal.EditorLevelLibrary.destroy_actor(actor)
        try:
            world_settings.set_editor_property("default_game_mode", previous_game_mode)
        except Exception:
            pass
        raise

    unreal.log("Sino Mudo: castelo montado e nível atual salvo.")
    unreal.log("GameMode padrão: SinoMudoGameMode.")
    unreal.log("NavMeshBoundsVolume cobre a área entre Arsenal e Câmara Final.")
    return spawned


if __name__ == "__main__":
    assemble()
