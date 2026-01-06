# Windows Quick Reference

## One-Command Build and Run

```powershell
# Build and run everything
.\scripts\build_and_run.ps1
```

## Step-by-Step Commands

### Initial Setup
```powershell
# Install Python dependencies
pip install -r requirements.txt
```

### Build Project
```powershell
# Create and enter build directory
mkdir build
cd build

# Configure with CMake
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build (choose one method)
cmake --build . --config Release
# OR using MSBuild directly:
msbuild pmr_benchmark.sln /p:Configuration=Release

# Return to project root
cd ..
```

### Run Individual Benchmarks
```powershell
# Vector benchmark
.\build\Release\benchmark_vector.exe

# String benchmark
.\build\Release\benchmark_string.exe

# Map benchmark
.\build\Release\benchmark_map.exe

# Mixed workload benchmark
.\build\Release\benchmark_mixed.exe
```

### Quick Test Mode (Fast)
```powershell
.\build\Release\benchmark_vector.exe --quick
.\build\Release\benchmark_string.exe --quick
.\build\Release\benchmark_map.exe --quick
.\build\Release\benchmark_mixed.exe --quick
```

### Generate CSV Data
```powershell
# Create results directory
mkdir results\raw -Force

# Run benchmarks with CSV output
.\build\Release\benchmark_vector.exe --csv > results\raw\vector.csv
.\build\Release\benchmark_string.exe --csv > results\raw\string.csv
.\build\Release\benchmark_map.exe --csv > results\raw\map.csv
.\build\Release\benchmark_mixed.exe --csv > results\raw\mixed.csv
```

### Generate Reports and Plots
```powershell
# Generate markdown report
python scripts/generate_report.py results/

# Generate visualization plots
python scripts/plot_results.py results/
```

### View Results
```powershell
# View text output
type results\benchmark_vector.txt

# View markdown report
type results\reports\benchmark_report.md

# Open plots
start results\plots\speedup_summary.png
start results\plots\vector_push_back_comparison.png
```

## Common Tasks

### Clean and Rebuild
```powershell
# Remove build directory
Remove-Item -Recurse -Force build

# Remove results
Remove-Item -Recurse -Force results

# Rebuild
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
cd ..
```

### Run Multiple Iterations
```powershell
# Run benchmark 5 times
for ($i=1; $i -le 5; $i++) {
    Write-Host "Run $i of 5..."
    .\build\Release\benchmark_vector.exe --csv > results\raw\vector_run_$i.csv
    Start-Sleep -Seconds 2
}
```

### Extract Key Metrics
```powershell
# Search for speedup information
Select-String "Speedup" results\reports\benchmark_report.md

# Search for determinism information
Select-String "Determinism" results\reports\benchmark_report.md

# View all PMR improvements
Select-String "pmr" results\reports\benchmark_report.md
```

## PowerShell Script Options

### Full Run
```powershell
.\scripts\build_and_run.ps1
```

### Quick Mode
```powershell
.\scripts\build_and_run.ps1 -Quick
```

### Skip Building
```powershell
.\scripts\build_and_run.ps1 -SkipBuild
```

### Skip Plots
```powershell
.\scripts\build_and_run.ps1 -SkipPlots
```

### Combined Options
```powershell
.\scripts\build_and_run.ps1 -Quick -SkipPlots
```

## Troubleshooting

### Check if executables exist
```powershell
Test-Path .\build\Release\benchmark_vector.exe
```

### Check Python installation
```powershell
python --version
pip --version
```

### Check CMake installation
```powershell
cmake --version
```

### Check compiler
```powershell
# Visual Studio 2019/2022
cl.exe
```

### View build errors
```powershell
# Check the CMake output carefully
# Look for missing dependencies or compiler errors
```

## Performance Tips

### Set Process Priority
1. Run benchmark
2. Open Task Manager
3. Find benchmark_*.exe process
4. Right-click → Set Priority → High

### Close Background Apps
```powershell
# Close unnecessary applications
Stop-Process -Name "chrome", "firefox", "slack" -ErrorAction SilentlyContinue
```

### Disable Windows Defender (Temporarily)
```powershell
# Run PowerShell as Administrator
Set-MpPreference -DisableRealtimeMonitoring $true

# Remember to re-enable after benchmarking!
Set-MpPreference -DisableRealtimeMonitoring $false
```

## File Locations

| File Type | Location |
|-----------|----------|
| Executables | `build\Release\*.exe` |
| CSV Data | `results\raw\*.csv` |
| Text Reports | `results\*.txt` |
| Markdown Report | `results\reports\benchmark_report.md` |
| Plots | `results\plots\*.png` |
| Source Code | `src\*.cpp` |
| Utilities | `src\utils\*.hpp` |

## Getting Help

```powershell
# View script help
Get-Help .\scripts\build_and_run.ps1 -Detailed

# View benchmark options
.\build\Release\benchmark_vector.exe --help
```

---

**Quick Start:** `.\scripts\build_and_run.ps1`  
**View Results:** `type results\reports\benchmark_report.md`  
**Open Plots:** `start results\plots\speedup_summary.png`
