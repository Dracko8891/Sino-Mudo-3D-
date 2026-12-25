[CmdletBinding()]
param(
    [string]$EngineRoot = "",
    [ValidateSet("Editor", "Game")]
    [string]$Target = "Editor",
    [ValidateSet("Development", "DebugGame", "Shipping")]
    [string]$Configuration = "Development",
    [switch]$DryRun,
    [switch]$OpenEditor
)

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

$ProjectRoot = Split-Path -Parent $PSScriptRoot
$ProjectFile = Join-Path $ProjectRoot "SinoMudo.uproject"

if (-not (Test-Path -LiteralPath $ProjectFile -PathType Leaf)) {
    throw "Project descriptor not found: $ProjectFile"
}

if ([string]::IsNullOrWhiteSpace($EngineRoot)) {
    $Candidates = @(
        $env:UE_5_9_ROOT,
        "D:\Epic Games\UE_5.9",
        "C:\Program Files\Epic Games\UE_5.9"
    ) | Where-Object { -not [string]::IsNullOrWhiteSpace($_) }

    $EngineRoot = $Candidates | Where-Object {
        Test-Path -LiteralPath (Join-Path $_ "Engine\Build\BatchFiles\Build.bat")
    } | Select-Object -First 1
}

if ([string]::IsNullOrWhiteSpace($EngineRoot)) {
    throw "Unreal Engine 5.9 was not found. Pass -EngineRoot with the installed UE_5.9 folder."
}

$EngineRoot = (Resolve-Path -LiteralPath $EngineRoot).Path
$BuildScript = Join-Path $EngineRoot "Engine\Build\BatchFiles\Build.bat"
$EditorExe = Join-Path $EngineRoot "Engine\Binaries\Win64\UnrealEditor.exe"
$VersionFile = Join-Path $EngineRoot "Engine\Build\Build.version"

if (-not (Test-Path -LiteralPath $BuildScript -PathType Leaf)) {
    throw "Unreal Build.bat not found under: $EngineRoot"
}
if (-not (Test-Path -LiteralPath $VersionFile -PathType Leaf)) {
    throw "Unreal Build.version not found under: $EngineRoot"
}

$Version = Get-Content -LiteralPath $VersionFile -Raw | ConvertFrom-Json
if ($Version.MajorVersion -ne 5 -or $Version.MinorVersion -ne 9) {
    throw "Expected Unreal Engine 5.9; detected $($Version.MajorVersion).$($Version.MinorVersion).$($Version.PatchVersion)."
}

$TargetName = if ($Target -eq "Editor") { "SinoMudoEditor" } else { "SinoMudo" }
$Arguments = @(
    $TargetName,
    "Win64",
    $Configuration,
    "-Project=$ProjectFile",
    "-WaitMutex",
    "-FromMsBuild"
)

Write-Host "Engine: $EngineRoot"
Write-Host "Project: $ProjectFile"
Write-Host "Target: $TargetName Win64 $Configuration"

if ($DryRun) {
    Write-Host "DRY RUN: no build process was started."
    Write-Host ('Command: "{0}" {1}' -f $BuildScript, ($Arguments -join " "))
    exit 0
}

$LogDirectory = Join-Path $ProjectRoot "Saved\BuildLogs"
New-Item -ItemType Directory -Path $LogDirectory -Force | Out-Null
$Timestamp = Get-Date -Format "yyyyMMdd-HHmmss"
$LogFile = Join-Path $LogDirectory "build-$TargetName-$Timestamp.log"
$BuildExitCode = 1

Push-Location $ProjectRoot
try {
    & $BuildScript @Arguments 2>&1 | Tee-Object -FilePath $LogFile
    $BuildExitCode = $LASTEXITCODE
}
finally {
    Pop-Location
}

if ($BuildExitCode -ne 0) {
    Write-Error "Unreal build failed with exit code $BuildExitCode. Log: $LogFile"
    exit $BuildExitCode
}

Write-Host "BUILD PASSED. Log: $LogFile"

if ($OpenEditor) {
    if (-not (Test-Path -LiteralPath $EditorExe -PathType Leaf)) {
        throw "UnrealEditor.exe not found: $EditorExe"
    }
    Start-Process -FilePath $EditorExe -ArgumentList ('"{0}"' -f $ProjectFile)
}
