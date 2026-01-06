# Build and Run PMR Benchmark Suite
# PowerShell script for Windows

param(
    [switch]$Quick,
    [switch]$SkipBuild,
    [switch]$SkipPlots
)

Write-Host "=== PMR vs STD Benchmark Suite ===" -ForegroundColor Green
Write-Host ""

# Create build directory if it doesn't exist
if (-not $SkipBuild) {
    Write-Host "Building project..." -ForegroundColor Yellow
    
    if (-not (Test-Path "build")) {
        New-Item -ItemType Directory -Path "build" | Out-Null
    }
    
    Set-Location build
    
    # Configure
    Write-Host "Configuring with CMake..." -ForegroundColor Cyan
    cmake .. -DCMAKE_BUILD_TYPE=Release
    
    if ($LASTEXITCODE -ne 0) {
        Write-Host "CMake configuration failed!" -ForegroundColor Red
        Set-Location ..
        exit 1
    }
    
    # Build
    Write-Host "Building benchmarks..." -ForegroundColor Cyan
    cmake --build . --config Release
    
    if ($LASTEXITCODE -ne 0) {
        Write-Host "Build failed!" -ForegroundColor Red
        Set-Location ..
        exit 1
    }
    
    Set-Location ..
    Write-Host "Build completed successfully!" -ForegroundColor Green
    Write-Host ""
}

# Create results directories
Write-Host "Creating results directories..." -ForegroundColor Cyan
New-Item -ItemType Directory -Path "results\raw" -Force | Out-Null
New-Item -ItemType Directory -Path "results\reports" -Force | Out-Null
New-Item -ItemType Directory -Path "results\plots" -Force | Out-Null

# Determine quick mode flag
$quickFlag = if ($Quick) { "--quick" } else { "" }

if ($Quick) {
    Write-Host "Running in QUICK mode (reduced iterations)" -ForegroundColor Yellow
    Write-Host ""
}

# Check if executables exist
$benchmarks = @("benchmark_vector", "benchmark_string", "benchmark_map", "benchmark_mixed")
foreach ($bench in $benchmarks) {
    $exePath = "build\Release\$bench.exe"
    if (-not (Test-Path $exePath)) {
        Write-Host "Error: $exePath not found!" -ForegroundColor Red
        Write-Host "Please build the project first." -ForegroundColor Red
        exit 1
    }
}

# Run benchmarks
Write-Host "Running benchmarks..." -ForegroundColor Green
Write-Host ""

foreach ($bench in $benchmarks) {
    Write-Host "Running $bench..." -ForegroundColor Cyan
    
    $exePath = "build\Release\$bench.exe"
    
    # Run with CSV output
    & $exePath --csv $quickFlag | Out-File -FilePath "results\raw\$bench.csv" -Encoding UTF8
    
    if ($LASTEXITCODE -ne 0) {
        Write-Host "Error running $bench" -ForegroundColor Red
        exit 1
    }
    
    # Also save detailed output
    & $exePath $quickFlag | Out-File -FilePath "results\$bench.txt" -Encoding UTF8
    
    Write-Host "  [OK] $bench completed" -ForegroundColor Green
}

Write-Host ""
Write-Host "All benchmarks completed!" -ForegroundColor Green
Write-Host ""

# Generate report
Write-Host "Generating report..." -ForegroundColor Cyan
python scripts/generate_report.py results/

if ($LASTEXITCODE -eq 0) {
    Write-Host "  [OK] Report generated" -ForegroundColor Green
} else {
    Write-Host "  [WARNING] Report generation failed" -ForegroundColor Yellow
}

# Generate plots
if (-not $SkipPlots) {
    Write-Host "Generating plots..." -ForegroundColor Cyan
    python scripts/plot_results.py results/
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host "  [OK] Plots generated" -ForegroundColor Green
    } else {
        Write-Host "  [WARNING] Plot generation failed" -ForegroundColor Yellow
    }
}

# Summary
Write-Host ""
Write-Host "=== Results Summary ===" -ForegroundColor Green
Write-Host "Raw CSV data:      results\raw\" -ForegroundColor White
Write-Host "Detailed output:   results\" -ForegroundColor White
Write-Host "Report:            results\reports\benchmark_report.md" -ForegroundColor White
if (-not $SkipPlots) {
    Write-Host "Plots:             results\plots\" -ForegroundColor White
}
Write-Host ""
Write-Host "To view the report:" -ForegroundColor Cyan
Write-Host "  type results\reports\benchmark_report.md" -ForegroundColor White
Write-Host ""
