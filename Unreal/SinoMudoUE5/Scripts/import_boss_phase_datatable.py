"""Import the boss phase CSV as a typed DataTable inside Unreal Editor.
Existing data is exported to Saved/Backups before any reimport.
"""
from datetime import datetime, timezone
from pathlib import Path

import unreal

SCRIPT_DIR = Path(__file__).resolve().parent
PROJECT_DIR = Path(unreal.Paths.project_dir())
CSV_PATH = PROJECT_DIR / "Content" / "DataTables" / "CastleProgression" / "DT_SinoMudo_BossPhases.csv"
ASSET_NAME = "DT_SinoMudo_BossPhases"
PACKAGE_PATH = "/Game/DataTables/CastleProgression"
ASSET_PATH = PACKAGE_PATH + "/" + ASSET_NAME
ROW_STRUCT_PATH = "/Script/SinoMudo.SinoMudoBossPhaseRow"
EXPECTED_ROWS = 62

def _backup_existing_table(table):
    backup_dir = PROJECT_DIR / "Saved" / "Backups"
    backup_dir.mkdir(parents=True, exist_ok=True)
    stamp = datetime.now(timezone.utc).strftime("%Y%m%dT%H%M%SZ")
    backup_path = backup_dir / (ASSET_NAME + "_" + stamp + ".csv")
    exporter = getattr(unreal.DataTableFunctionLibrary, "export_data_table_to_csv_file", None)
    if exporter is None:
        raise RuntimeError("Unreal DataTable CSV export API is unavailable; refusing to overwrite.")
    if not exporter(table, str(backup_path)):
        raise RuntimeError("Could not back up the existing boss DataTable.")
    unreal.log("Boss DataTable backup: " + str(backup_path))

def import_boss_phase_table():
    if not CSV_PATH.is_file():
        raise RuntimeError("Boss phase CSV not found: " + str(CSV_PATH))
    row_struct = unreal.load_object(None, ROW_STRUCT_PATH)
    if not row_struct:
        raise RuntimeError("C++ row struct not found. Compile SinoMudoEditor first: " + ROW_STRUCT_PATH)
    unreal.EditorAssetLibrary.make_directory(PACKAGE_PATH)
    table = unreal.EditorAssetLibrary.load_asset(ASSET_PATH)
    if table:
        current_struct = table.get_editor_property("row_struct")
        if current_struct and current_struct != row_struct:
            raise RuntimeError("Existing DataTable uses a different row struct; refusing destructive reimport.")
        _backup_existing_table(table)
    else:
        factory = unreal.DataTableFactory()
        factory.set_editor_property("struct", row_struct)
        tools = unreal.AssetToolsHelpers.get_asset_tools()
        table = tools.create_asset(ASSET_NAME, PACKAGE_PATH, unreal.DataTable, factory)
        if not table:
            raise RuntimeError("Failed to create " + ASSET_PATH)
    fill = getattr(unreal.DataTableFunctionLibrary, "fill_data_table_from_csv_file", None)
    if fill is not None:
        imported = fill(table, str(CSV_PATH), row_struct)
    else:
        fill_instance = getattr(table, "fill_from_csv_file", None)
        if fill_instance is None:
            raise RuntimeError("Unreal DataTable CSV import API is unavailable.")
        imported = fill_instance(str(CSV_PATH), row_struct)
    if not imported:
        raise RuntimeError("Unreal rejected the boss phase CSV. Inspect the Output Log.")
    row_names = table.get_row_names()
    if len(row_names) != EXPECTED_ROWS:
        raise RuntimeError("Expected %d boss phase rows, imported %d." % (EXPECTED_ROWS, len(row_names)))
    if not unreal.EditorAssetLibrary.save_loaded_asset(table):
        raise RuntimeError("DataTable imported but could not be saved.")
    unreal.log("Imported %d boss phase rows into %s." % (len(row_names), ASSET_PATH))
    return table

def main():
    import_boss_phase_table()

if __name__ == "__main__":
    main()
