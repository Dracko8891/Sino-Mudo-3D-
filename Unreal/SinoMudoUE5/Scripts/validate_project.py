import json
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PROJECT = os.path.join(ROOT, "SinoMudo.uproject")
REQUIRED = [
    "Config/DefaultEngine.ini",
    "Config/DefaultInput.ini",
    "Source/SinoMudo/SinoMudo.Build.cs",
    "Source/SinoMudo.Target.cs",
    "Source/SinoMudoEditor.Target.cs",
    "Source/SinoMudo/SinoMudo.cpp",
    "Source/SinoMudo/Character/SinoMudoCharacter.h",
    "Source/SinoMudo/Character/SinoMudoCharacter.cpp",
    "Source/SinoMudo/Game/SinoMudoGameMode.h",
    "Source/SinoMudo/Game/SinoMudoGameMode.cpp",
    "Source/SinoMudo/World/SinoMudoBlockout.h",
    "Source/SinoMudo/World/SinoMudoBlockout.cpp",
    "Scripts/create_initial_wing.py",
    "Scripts/build_windows.ps1",
]

with open(PROJECT, "r", encoding="utf-8") as handle:
    project = json.load(handle)

assert project.get("EngineAssociation") == "5.9", "Unexpected engine association"
assert any(module.get("Name") == "SinoMudo" for module in project.get("Modules", [])), (
    "SinoMudo runtime module is missing"
)

missing = [path for path in REQUIRED if not os.path.isfile(os.path.join(ROOT, path))]
if missing:
    raise SystemExit("Missing required project files:\n- " + "\n- ".join(missing))

print("Unreal scaffold structure OK: UE 5.9 project descriptor and", len(REQUIRED), "required files.")
print("This check does not compile C++ or validate an Unreal Editor level.")
