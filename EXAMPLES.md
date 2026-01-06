# Example Usage

This file demonstrates how to build and run the PMR benchmark suite from scratch.

## Fresh Start

```powershell
# Navigate to project directory
cd C:\Users\Sapta\Documents\learning\pmr-benchmark

# Clean previous builds (if any)
if (Test-Path build) { Remove-Item -Recurse -Force build }
if (Test-Path results) { Remove-Item -Recurse -Force results }

# Install Python dependencies
pip install -r requirements.txt

# Build the project
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
cd ..

# Run a single benchmark
.\build\Release\benchmark_vector.exe

# Run all benchmarks and generate reports
.\scripts\build_and_run.ps1

# View results
type results\reports\benchmark_report.md
```

## Quick Test Mode

For rapid testing during development:

```powershell
.\build\Release\benchmark_vector.exe --quick
```

This runs only 10 iterations instead of 100 (much faster).

## CSV Output Only

To get just the CSV data without detailed output:

```powershell
.\build\Release\benchmark_vector.exe --csv > my_results.csv
```

## Running Multiple Times for Statistics

For publication-quality results, run multiple times:

```powershell
# Create directory for multiple runs
mkdir results\runs -Force

# Run 5 times
for ($i=1; $i -le 5; $i++) {
    Write-Host "Run $i of 5..."
    .\build\Release\benchmark_vector.exe --csv > results\runs\vector_run_$i.csv
    Start-Sleep -Seconds 2  # Cool down between runs
}

# Calculate median of medians (use your own analysis script)
```

## Analyzing Results

### View Text Output
```powershell
type results\benchmark_vector.txt
```

### View CSV in Excel/Calc
Open `results/raw/vector.csv` in your spreadsheet application.

### Generate Custom Plots

Create your own Python script:

```python
import pandas as pd
import matplotlib.pyplot as plt

# Load data
df = pd.read_csv('results/raw/vector.csv')

# Filter for specific benchmark
vector_df = df[df['benchmark'] == 'vector_push_back']

# Plot mean times
plt.bar(vector_df['allocator'], vector_df['mean'])
plt.ylabel('Mean Time (µs)')
plt.title('Vector Push Back Performance')
plt.xticks(rotation=45)
plt.tight_layout()
plt.savefig('my_plot.png')
```

## Customizing Benchmarks

### Change Parameters

Edit `src/benchmark_vector.cpp`:

```cpp
// Line ~15
constexpr size_t NUM_ITERATIONS = 200;  // More iterations
constexpr size_t NUM_ELEMENTS = 2000;   // More elements
constexpr size_t BUFFER_SIZE = 16 * 1024;  // Smaller buffer
```

Rebuild:
```bash
cd build
cmake --build . --config Release
```

### Add New Benchmark

1. Create `src/benchmark_mytest.cpp`
2. Add to `CMakeLists.txt`:
```cmake
add_executable(benchmark_mytest src/benchmark_mytest.cpp)
target_link_libraries(benchmark_mytest benchmark_utils)
```
3. Rebuild and run

## Troubleshooting

### CMake Not Found
```powershell
# Download from cmake.org
# Or install via Chocolatey:
choco install cmake
```

### Compiler Too Old
Need C++17 support (MSVC 2017+)

Check version:
```powershell
cl.exe
```

Install Visual Studio 2019 or 2022 with C++ tools.

### Python Import Errors
```powershell
pip install pandas matplotlib numpy
```

### Build Errors
Check you're in Release mode:
```powershell
cmake .. -DCMAKE_BUILD_TYPE=Release
```

Clean and rebuild:
```powershell
Remove-Item -Recurse -Force build
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
cd ..
```

## Example Workflow for Blog Post

1. **Build and run benchmarks:**
   ```powershell
   .\scripts\build_and_run.ps1
   ```

2. **Extract key metrics:**
   ```powershell
   Select-String "Speedup" results\reports\benchmark_report.md
   Select-String "Determinism" results\reports\benchmark_report.md
   ```

3. **Copy plots to blog:**
   ```powershell
   Copy-Item results\plots\speedup_summary.png ~\blog\images\
   Copy-Item results\plots\vector_push_back_comparison.png ~\blog\images\
   ```

4. **Reference in blog:**
   ```markdown
   ![Performance Comparison](images/speedup_summary.png)
   
   As shown in the benchmark results, PMR containers demonstrate 
   2-3x speedup for vector operations...
   ```

## Advanced: CI Integration

The project includes GitHub Actions workflow:

```yaml
# .github/workflows/benchmark.yml
# Automatically runs on every commit
```

Results are uploaded as artifacts.

## Getting Help

- Check [README.md](README.md) for full documentation
- Read [methodology.md](docs/methodology.md) for details
- See [QUICKSTART.md](docs/QUICKSTART.md) for basics
- Open an issue on GitHub

## Success Indicators

You've successfully run the benchmarks when you see:

```
results/
├── raw/           # 4 CSV files
├── reports/       # benchmark_report.md
└── plots/         # Multiple PNG files
```

And when you can:
- Open `benchmark_report.md` and see results
- View plots in `results/plots/`
- See speedup comparisons
- Understand the performance differences

---

**Happy Benchmarking!** 🎯
