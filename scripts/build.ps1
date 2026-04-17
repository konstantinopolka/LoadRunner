param(
    [ValidateSet("Debug", "Release")]
    [string]$Configuration = "Debug",
    [switch]$UseDotNet
)

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

$repoRoot = Split-Path -Parent $PSScriptRoot
Set-Location $repoRoot

$solutionPath = Join-Path $repoRoot "LB3.sln"
if (-not (Test-Path $solutionPath)) {
    throw "Could not find LB3.sln in $repoRoot"
}

function Invoke-BuildTool {
    param(
        [Parameter(Mandatory = $true)]
        [string]$ToolPath,
        [Parameter(Mandatory = $true)]
        [string[]]$Arguments
    )

    Write-Host "Running: $ToolPath $($Arguments -join ' ')"
    $buildOutput = & $ToolPath @Arguments 2>&1
    $exitCode = $LASTEXITCODE

    $buildOutput | ForEach-Object { Write-Host $_ }

    if ($exitCode -ne 0) {
        if ($buildOutput -match "MSB3644") {
            Write-Host ""
            Write-Host "MSB3644 detected: install .NET Framework 4.8 Developer Pack." -ForegroundColor Yellow
            Write-Host "Download: https://dotnet.microsoft.com/en-us/download/dotnet-framework/net48" -ForegroundColor Yellow
        }

        exit $exitCode
    }
}

if ($UseDotNet) {
    $dotnetCommand = Get-Command dotnet -ErrorAction SilentlyContinue
    if (-not $dotnetCommand) {
        throw "dotnet CLI was not found on PATH. Install .NET SDK first."
    }

    Invoke-BuildTool -ToolPath $dotnetCommand.Source -Arguments @("build", "LB3.sln", "-c", $Configuration)
}
else {
    $msbuildCommand = Get-Command msbuild -ErrorAction SilentlyContinue
    $msbuildPath = $null

    if ($msbuildCommand) {
        $msbuildPath = $msbuildCommand.Source
    }
    else {
        $vswherePath = Join-Path ${env:ProgramFiles(x86)} "Microsoft Visual Studio\Installer\vswhere.exe"
        if (Test-Path $vswherePath) {
            $msbuildPath = & $vswherePath -latest -requires Microsoft.Component.MSBuild -find "MSBuild\**\Bin\MSBuild.exe" | Select-Object -First 1
        }
    }

    if (-not $msbuildPath) {
        throw "MSBuild was not found. Install Visual Studio Build Tools with MSBuild + .NET Framework 4.8 tools."
    }

    Invoke-BuildTool -ToolPath $msbuildPath -Arguments @("LB3.sln", "/p:Configuration=$Configuration")
}

$exePath = Join-Path $repoRoot "bin\$Configuration\LB3.exe"
if (Test-Path $exePath) {
    Write-Host "Build succeeded: $exePath" -ForegroundColor Green
}
else {
    Write-Host "Build succeeded but executable was not found at $exePath" -ForegroundColor Yellow
}
