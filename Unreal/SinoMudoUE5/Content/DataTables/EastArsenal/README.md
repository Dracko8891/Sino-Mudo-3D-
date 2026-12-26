# East Arsenal content and blockout integration

## Source DataTables

- `DT_SinoMudo_EastArsenal_Narrative.csv` → `FSinoMudoNarrativeRow`
- `DT_SinoMudo_EastArsenal_MaterialPuzzles.csv` → `FSinoMudoMaterialPuzzleRow`

Import them in Unreal 5.9 into `Content/DataTables/EastArsenal`, using the row structs above. The runtime `USinoMudoContentSubsystem` loads the expected asset paths from `Config/DefaultGame.ini` once at game-instance initialization and exposes Blueprint-callable row lookups. Missing assets or wrong row structs log a warning/error and safely return false; no per-frame polling is added.

These CSVs are authored project content, **not** output from a confirmed Nemotron run. Frequencies and transmission values are fictional gameplay tuning values, not physical acoustic measurements.

## Greybox

Add `ASinoMudoEastArsenalBlockout` to the East Arsenal level in the Unreal Editor. Its construction-time generation creates four connected collision-enabled room plates, cube walls with portal openings and stair flights across the authored elevations. It does not create a .umap, assign progression gates, place NavMeshBoundsVolumes, or replace final art.

## Performance constraints

Performance budget: no Lumen, no Virtual Shadow Maps. Target 512 px textures and use packed ORM textures (R=AO, G=roughness, B=metallic). The blockout actor has ticking disabled; the content subsystem loads tables once and performs lookups on demand.
