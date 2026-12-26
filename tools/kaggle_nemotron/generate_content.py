"""Generate Unreal Engine 5.9 DataTable JSON with NVIDIA Nemotron 3 Ultra."""
from __future__ import annotations
import argparse
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.kaggle_nemotron import NemotronClient, validate_json_report

MATERIALS = {
    "basalt_absorptive": {"transmission": 0.18, "role": "absorbs most sound and attenuates clues"},
    "slate_conductive": {"transmission": 0.88, "role": "conducts vibration and carries resonance"},
    "aged_copper": {"transmission": 0.94, "role": "rings clearly and sustains a long resonance"},
}

def validate_content_payload(data: dict) -> dict:
    if not isinstance(data, dict) or set(data) != {"narrative", "puzzles"}:
        raise ValueError("Output must contain only narrative and puzzles arrays.")
    narrative, puzzles = data["narrative"], data["puzzles"]
    if not isinstance(narrative, list) or not 6 <= len(narrative) <= 12:
        raise ValueError("narrative must contain 6-12 rows.")
    if not isinstance(puzzles, list) or len(puzzles) != 3:
        raise ValueError("puzzles must contain exactly three rows.")
    names = set()
    for i, row in enumerate(narrative, 1):
        if not isinstance(row, dict) or set(row) != {"Name", "Speaker", "Dialogue", "Trigger", "Sequence"}:
            raise ValueError(f"Invalid narrative DataTable row {i}.")
        if not all(isinstance(row[k], str) and row[k].strip() for k in ("Name", "Speaker", "Dialogue", "Trigger")):
            raise ValueError(f"Empty narrative field in row {i}.")
        if row["Name"] in names or not isinstance(row["Sequence"], int) or row["Sequence"] < 0:
            raise ValueError("Narrative names must be unique and Sequence non-negative.")
        names.add(row["Name"])
    puzzle_names, material_ids = set(), set()
    required = {"Name", "MaterialId", "ResonantFrequencyHz", "FrequencyToleranceHz", "RequiredStrikes", "Transmission", "Hint", "Solution"}
    for i, row in enumerate(puzzles, 1):
        if not isinstance(row, dict) or set(row) != required:
            raise ValueError(f"Invalid puzzle DataTable row {i}.")
        material = row["MaterialId"]
        if material not in MATERIALS or material in material_ids or row["Name"] in puzzle_names:
            raise ValueError("Puzzle names and material IDs must be unique and supported.")
        for key in ("ResonantFrequencyHz", "FrequencyToleranceHz", "Transmission"):
            if isinstance(row[key], bool) or not isinstance(row[key], (int, float)):
                raise ValueError(f"{key} must be numeric.")
        if not 80 <= row["ResonantFrequencyHz"] <= 1800 or not 5 <= row["FrequencyToleranceHz"] <= 250:
            raise ValueError("Puzzle frequency outside gameplay bounds.")
        if not 1 <= row["RequiredStrikes"] <= 8 or not 0 <= row["Transmission"] <= 1:
            raise ValueError("Puzzle strike/transmission outside gameplay bounds.")
        if not all(isinstance(row[k], str) and row[k].strip() for k in ("Hint", "Solution")):
            raise ValueError("Puzzle hint and solution must be non-empty.")
        puzzle_names.add(row["Name"]); material_ids.add(material)
    return data

def build_prompt() -> str:
    return json.dumps({
        "project": "Sino Mudo",
        "task": "Create original Brazilian Portuguese lore/dialogue rows and acoustic material puzzle DataTable rows for Unreal Engine 5.9.",
        "world": "A quiet ancient sanctuary where the player uses a bell and echo pulses to read material responses. Restrained environmental storytelling; no combat lore.",
        "material_roles": MATERIALS,
        "schema": {
            "narrative": [{"Name":"LORE_001","Speaker":"Eco","Dialogue":"...","Trigger":"echo_pulse","Sequence":1}],
            "puzzles": [{"Name":"PUZZLE_BASALT","MaterialId":"basalt_absorptive","ResonantFrequencyHz":220,"FrequencyToleranceHz":30,"RequiredStrikes":2,"Transmission":0.18,"Hint":"...","Solution":"..."}]
        },
        "rules": [
            "Return strict JSON only, without markdown fences.",
            "Create 6-12 narrative rows and exactly 3 puzzle rows, one for each material.",
            "Use Brazilian Portuguese. Keep clues coherent and solvable.",
            "Numeric fields are game-design tuning values, not measured physical constants.",
            "Use exactly the property names and types shown in schema."
        ]
    }, ensure_ascii=False)

def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--output-dir", default="artifacts/unreal_datatables")
    args = parser.parse_args()
    raw = NemotronClient(timeout=180, max_retries=2).ask(
        build_prompt(),
        system="You are a senior narrative systems designer. Return valid JSON only.",
        max_tokens=8192,
        temperature=0.35,
    )
    payload = validate_content_payload(validate_json_report(raw))
    out = Path(args.output_dir); out.mkdir(parents=True, exist_ok=True)
    outputs = [
        ("DT_SinoMudo_Narrative.json", payload["narrative"]),
        ("DT_SinoMudo_MaterialPuzzles.json", payload["puzzles"]),
    ]
    for filename, rows in outputs:
        (out / filename).write_text(json.dumps(rows, ensure_ascii=False, indent=2, allow_nan=False) + "\n", encoding="utf-8")
    (out / "generation_report.json").write_text(json.dumps({
        "status": "generated", "model": "nvidia/nemotron-3-ultra-550b-a55b",
        "narrative_rows": len(payload["narrative"]), "puzzle_rows": len(payload["puzzles"]),
        "numeric_values_are_gameplay_tuning": True
    }, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    print("Nemotron DataTables generated and schema-validated.")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
