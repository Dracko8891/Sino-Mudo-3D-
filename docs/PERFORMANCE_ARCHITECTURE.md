# Sino Mudo — Runtime Performance and Scalability

## Default renderer policy (UE 5.9)

The project defaults to a low-cost raster path: Lumen GI/reflections are disabled, Virtual Shadow Maps are disabled, and conventional shadow maps use a restrained cascade/resolution budget. TSR is enabled as the temporal upscaler; the runtime quality tier adjusts the input resolution budget through Unreal scalability. These are initial settings, not measured FPS guarantees.

Distant decorative geometry should be culled with authored Cull Distance Volumes and per-mesh min/max draw distances. The project-level view-distance scale is conservative, but volumes must be placed in the actual level and must never include puzzle markers, doors, navigation landmarks, checkpoints or exits. Volumetric fog is disabled in the default profile.

## Actor and component rules

- Actors/components without periodic work must set PrimaryActorTick.bCanEverTick = false.
- Prefer delegates, timers and explicit events over per-frame polling.
- Noncritical AI/ambient actors may increase tick interval with player distance. Gameplay-critical timers and collision must not be throttled.
- Keep listener registries weak and remove invalid objects.
- PBR runtime textures should use packed ORM: R=ambient occlusion, G=roughness, B=metallic. Keep normal and base color separate. Procedural PBR coefficients are estimates, not measured material calibration.

## Acoustic model scope

The first acoustic pass is an event-driven gameplay model, not a wave-equation solver. It uses source frequency, radial falloff, one obstruction sample and authored material transmission factors. Basalt absorbs strongly; slate and aged copper transmit more strongly and can respond inside a configured frequency tolerance. These are gameplay tuning coefficients, not physical measurements.

## Profiling and acceptance

On target hardware, record median/p95 frame time, game thread, render thread, GPU time, memory and streaming pressure. Use stat unit, stat gpu, stat streaming, profilegpu and Unreal Insights. Compare identical camera paths. Do not claim FPS gains until measured.

No Unreal compile, Editor launch or runtime benchmark is performed in GitHub Actions.


## Cull-distance and material-content setup

The global view-distance scale is conservative and volumetric fog is disabled in the default profile. This does not instantiate Cull Distance Volumes automatically. Place volumes in each authored level and restrict them to decorative static meshes; never cull puzzle targets, doors, gates, portals, checkpoints or navigation geometry. Review visibility from all intended camera routes.

For PBR assets, use packed ORM (R=AO, G=roughness, B=metallic). The Kaggle CUDA generator writes an ORM map for each procedural material; generated maps are estimates and require visual review in Unreal. No texture is a measured scan.
