param(
    [string]$Label = "",
    [string]$ExecutablePath = ""
)

$ErrorActionPreference = "Stop"

if ([string]::IsNullOrWhiteSpace($Label)) {
    $Label = Read-Host "Enter benchmark label"
}

if ([string]::IsNullOrWhiteSpace($Label)) {
    throw "Benchmark label cannot be empty."
}

$safeLabel = (
    $Label.Trim() -replace '[\\/:*?"<>|]', '-'
).TrimEnd([char[]]". ")

if ([string]::IsNullOrWhiteSpace($safeLabel)) {
    throw "Benchmark label must contain a usable directory name."
}

$repoRoot = Split-Path -Parent $PSScriptRoot

if ([string]::IsNullOrWhiteSpace($ExecutablePath)) {
    $ExecutablePath = Join-Path `
        $repoRoot `
        "build\bin\JGameECSBenchmarks.exe"
}

$ExecutablePath = (
    Get-Item -LiteralPath $ExecutablePath
).FullName

$buildInfo = @(& $ExecutablePath --build-info)
$buildInfoExitCode = $LASTEXITCODE

if (
    $buildInfoExitCode -ne 0 -or
    $buildInfo -notcontains "JGE_ECS_BENCHMARK_RELEASE=1"
) {
    throw (
        "The executable did not confirm a Release benchmark build. " +
        "Reconfigure and rebuild JGameECSBenchmarks in Release."
    )
}

Write-Host "Using $ExecutablePath"
Write-Host "Release benchmark configuration confirmed."

$resultDirectory = Join-Path `
    (Join-Path $PSScriptRoot "ECS\Results") `
    $safeLabel

New-Item `
    -ItemType Directory `
    -Force `
    -Path $resultDirectory |
    Out-Null

$utf8 = [System.Text.UTF8Encoding]::new($false)

foreach ($run in 1..3) {
    $resultFile = Join-Path `
        $resultDirectory `
        "ecs-benchmark-$safeLabel-release-$run.txt"

    Write-Host "`nStarting benchmark run $run of 3..." `
        -ForegroundColor Cyan

    $timer = [System.Diagnostics.Stopwatch]::StartNew()

    $writer = [System.IO.StreamWriter]::new(
        $resultFile,
        $false,
        $utf8
    )

    try {
        & $ExecutablePath | ForEach-Object {
            $writer.WriteLine($_)
            Write-Host $_
        }

        $runExitCode = $LASTEXITCODE
    }
    finally {
        $writer.Dispose()
        $timer.Stop()
    }

    if ($runExitCode -ne 0) {
        throw "Benchmark run $run failed. Output saved to $resultFile"
    }

    Write-Host (
        "Completed in {0:F2} seconds" -f
        $timer.Elapsed.TotalSeconds
    ) -ForegroundColor Yellow

    Write-Host "Saved to $resultFile" -ForegroundColor Green
}