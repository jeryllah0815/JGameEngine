$label = (Read-Host "Enter benchmark label (e.g. baseline, swap-pop-fix)").Trim()
if ([string]::IsNullOrWhiteSpace($label)) {
    throw "Benchmark label cannot be empty."
}

$safeLabel = ($label -replace '[\\/:*?"<>|]', '-').Trim()

$repoRoot = Split-Path -Parent $PSScriptRoot
$outDir = $PSScriptRoot

$candidates = @(
    Join-Path $repoRoot "build\bin\Release\JGameECSBenchmarks.exe"
    Join-Path $repoRoot "build\bin\JGameECSBenchmarks.exe"
    Join-Path $repoRoot "build\Release\JGameECSBenchmarks.exe"
)

$exePath = $candidates | Where-Object { Test-Path $_ } | Select-Object -First 1
if (-not $exePath) {
    throw "Could not find JGameECSBenchmarks.exe. Checked:`n  " + ($candidates -join "`n  ")
}

1..3 | ForEach-Object {
    $run = $_
    $resultFile = Join-Path $outDir "ecs-benchmark-$safeLabel-release-$run.txt"

    Write-Host "`nStarting benchmark run $run of 3..." -ForegroundColor Cyan

    $timer = [System.Diagnostics.Stopwatch]::StartNew()

    & $exePath |
        Tee-Object -FilePath $resultFile |
        ForEach-Object { Write-Host $_ }

    $timer.Stop()

    if ($LASTEXITCODE -ne 0) {
        throw "Benchmark run $run failed."
    }

    Write-Host "Completed in $($timer.Elapsed.TotalSeconds) seconds" -ForegroundColor Yellow
    Write-Host "Saved to $resultFile" -ForegroundColor Green
}