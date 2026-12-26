# Sino Mudo DataTable source files

These CSV files are import-ready source data for Unreal Engine 5.9 DataTables. They are authored design seeds for East Arsenal, **not** output from a confirmed Nemotron run.

| CSV | Row struct | Intended asset |
|---|---|---|
| `DT_SinoMudo_EastArsenal_Narrative.csv` | `FSinoMudoNarrativeRow` | `DT_EastArsenal_Narrative` |
| `DT_SinoMudo_EastArsenal_MaterialPuzzles.csv` | `FSinoMudoMaterialPuzzleRow` | `DT_EastArsenal_MaterialPuzzles` |

## Import

1. In the Content Browser, create `Content/DataTables/EastArsenal`.
2. Import each CSV as a DataTable and select the matching row struct from `Source/SinoMudo/Content/SinoMudoContentTypes.h`.
3. Keep the source CSV beside the resulting `.uasset` for review and repeatable reimport.
4. Assign the resulting DataTables to the East Arsenal level/Blueprint configuration. The source-only repository does not fabricate binary `.uasset` files.

The frequency and transmission values are fictional gameplay tuning parameters. They are not physical measurements. Basalt is treated as absorptive; slate and aged copper carry the resonance clues.

The content graph is in `world/wing-expansion-plan.json`. It defines room IDs, gate links, puzzles, checkpoints, lore collectibles and the return shortcut. It remains a progression contract until the rooms and actors are placed in an Unreal level.

Performance constraints remain unchanged: no Lumen, no Virtual Shadow Maps, target 512 px textures with packed ORM (R=AO, G=roughness, B=metallic), and event-driven/adaptive tick throttling.
