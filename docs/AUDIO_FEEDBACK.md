# Dynamic audio and low-cost resonance feedback

The acoustic component accepts an optional ResonanceSound asset per architectural material instance. It adjusts pitch from the received frequency and displays the material/frequency in the HUD. Basalt remains absorptive and does not trigger a resonance response.

Sensory enemies accept an optional looping ThreatLoopSound. The enemy updates volume and pitch at its distance-throttled AI cadence, weighting the signal by proximity and alert/pursuit state. The sound asset must be configured as a loop; if no asset is assigned, no audio component is created.

Echo Pulse draws three thin concentric HUD rings for less than one second. The effect uses simple Canvas line segments, no Niagara system, translucency volume, screen flash or persistent post-process. It is a screen-space readability cue, not a world-space simulated wave.

Sound assets, attenuation, reverb volumes and camera/force-feedback assets remain content-authoring tasks. The code exposes optional hooks; it does not fabricate sound assets. No runtime audio mix, haptic device or camera shake was tested.
