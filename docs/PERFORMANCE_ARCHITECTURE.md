# Sino Mudo — Runtime Performance and Scalability

## Goals

The runtime performance controller protects frame pacing on weaker GPUs while preserving gameplay readability and deterministic rules. It is a rendering-quality controller, not a substitute for profiling or content optimization.

## Runtime adaptive tiers

Implemented by `USinoMudoPerformanceSubsystem`, an auto-instanced `UTickableWorldSubsystem`:

| Tier | Resolution scale | Scalability groups | Extra reductions |
|---|---:|---:|---|
| Low | 65% | Low | Motion blur off, reduced bloom, volumetric fog off, detail mode low |
| Balanced | 82% | Medium | Reduced motion blur and bloom, detail mode medium |
| High | 100% | High (not Epic) | Full configured effects for this project |

The controller samples world frame time in two-second windows. It steps down after two consecutive windows with frame times above 24 ms (below roughly 41.7 FPS), and steps up only after eight stable windows below 18 ms (above roughly 55.6 FPS). The gap between thresholds is intentional hysteresis to avoid rapid quality oscillation.

Automatic scaling starts enabled. A Blueprint or settings menu can disable it, inspect the current tier and average FPS, or choose a manual tier. Choosing a manual tier disables automatic changes until explicitly re-enabled. When disabled, the world subsystem also stops ticking instead of waking every frame only to return immediately. The interaction prompt keeps its 10 Hz sampling cadence without accumulating timing drift after a long frame hitch.

## Protected invariants

The controller must never change:
- collision, hit tests, movement, stairs or traversal;
- interaction range, prompts, puzzle state or progression;
- save/checkpoint state;
- visibility of gameplay-critical markers, gates, exits or accessibility cues.

Only rendering scalability and nonessential visual effects are adjusted.

## Additional content-side optimization requirements

These are project authoring rules, not yet claimed as implemented runtime features:

1. Use Static Mesh LODs and Nanite only where the target hardware supports them and profiling justifies the cost.
2. Use HLODs / level streaming for large castle wings; avoid loading distant wings and their high-resolution assets simultaneously.
3. Set per-mesh cull distances for decorative clutter. Never cull navigation landmarks or gameplay-critical interactables.
4. Enable density scaling for foliage and grass before expecting foliage scalability groups to reduce instance counts.
5. Use texture streaming, sensible texture dimensions, mipmaps and measured texture-pool budgets. Do not hardcode a universal pool size before profiling target GPUs.
6. Prefer baked/static lighting for non-changing architecture where visual direction permits. Avoid requiring Lumen, hardware ray tracing or virtual shadow maps on the minimum-spec profile without measured evidence.
7. Reduce translucent overdraw, expensive masked materials, real-time reflections, dynamic shadow casters and full-screen post-process effects.
8. Disable Actor/component Tick when not needed. Use timers, event-driven updates, distance-based update rates and significance tiers for noncritical actors.
9. Pool frequently spawned cosmetic effects instead of repeatedly creating and destroying actors.
10. Keep audio, animation, AI and physics budgets separate from render scalability. Lowering resolution will not fix a CPU-bound frame.

## Profiling and acceptance

Profile representative scenes on the minimum supported hardware and a reference PC. Record median and 95th-percentile frame time, GPU time, game-thread time, render-thread time, memory use and texture streaming pool pressure.

Useful Unreal diagnostics during local Editor/runtime testing:
- `stat unit` and `stat gpu` for CPU/GPU frame breakdown;
- `stat streaming` for texture streaming pressure;
- `profilegpu` for a GPU event breakdown;
- Unreal Insights for CPU/game-thread/render-thread analysis.

Acceptance targets are measured, not assumed:
- no gameplay-critical object disappears at Low tier;
- no rapid quality oscillation around a threshold;
- manual quality selection remains stable while auto mode is disabled;
- the controller does not run in editor-only worlds or dedicated-server worlds;
- compare identical camera paths and scene states across Low, Balanced and High.

## Current limitations

- The adaptive controller is source-implemented but not compiled or exercised in UE 5.9 yet.
- FPS/frame-time sampling is a coarse signal. It does not independently identify CPU-bound versus GPU-bound frames; reducing graphics may not improve a CPU bottleneck.
- The Low/Balanced/High numeric values are starting presets, not benchmark-derived final calibration.
- Asset LOD/HLOD authoring, streaming volumes, cull distances, material variants, actor significance and pooled VFX require content-specific implementation and in-Editor validation.
- GitHub Actions must validate source/configuration only. Do not attempt to compile or launch Unreal Engine on a Linux runner.
