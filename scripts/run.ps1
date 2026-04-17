param(
    [ValidateSet("Debug", "Release")]
    [string]$Configuration = "Debug",
    [switch]$NoBuild,
    [switch]$UseDotNetBuild
)

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

$repoRoot = Split-Path -Parent $PSScriptRoot
$exePath = Join-Path $repoRoot "bin\$Configuration\LB3.exe"
$buildScript = Join-Path $PSScriptRoot "build.ps1"

if (-not (Test-Path $exePath)) {
    if ($NoBuild) {
        throw "Executable not found at $exePath and -NoBuild was provided."
    }

    if (-not (Test-Path $buildScript)) {
        throw "Missing build script: $buildScript"
    }

    $buildArgs = @("-Configuration", $Configuration)
    if ($UseDotNetBuild) {
        $buildArgs += "-UseDotNet"
    }

    & $buildScript @buildArgs
    if ($LASTEXITCODE -ne 0) {
        exit $LASTEXITCODE
    }
}

if (-not (Test-Path $exePath)) {
    throw "Executable still not found after build: $exePath"
}

Write-Host "Starting $exePath"
Start-Process -FilePath $exePath
