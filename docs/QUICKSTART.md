# Quick Start Guide

## 1. Build the Project

```powershell
# Create build directory
mkdir build
cd build

# Configure with CMake
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build
cmake --build . --config Release

# Go back to project root
cd ..
```

## 2. Run a Single Benchmark

```powershell
.\build\Release\benchmark_vector.exe
```

## 3. Run All Benchmarks

```powershell
# Option 1: Use the automated script (recommended)
.\scripts\build_and_run.ps1

# Option 2: Manual execution
# Create results directories
mkdir results\raw -Force
mkdir results\reports -Force
mkdir results\plots -Force

# Run each benchmark
.\build\Release\benchmark_vector.exe --csv > results\raw\vector.csv
.\build\Release\benchmark_string.exe --csv > results\raw\string.csv
.\build\Release\benchmark_map.exe --csv > results\raw\map.csv
.\build\Release\benchmark_mixed.exe --csv > results\raw\mixed.csv

# Generate report
python scripts/generate_report.py results/

# Generate plots
python scripts/plot_results.py results/
```

## 4. Quick Test Mode

For faster testing during development:

```powershell
.\build\Release\benchmark_vector.exe --quick
```

This runs only 10 iterations instead of 100.

## 5. View Results

### Text Output
```powershell
type results\benchmark_vector.txt
```

### Report
```powershell
type results\reports\benchmark_report.md
```

### Plots
Navigate to `results/plots/` directory and open PNG files.

## 6. Understanding Output

Each benchmark produces:

1. **CSV file** (`results/raw/*.csv`) - Raw data for analysis
2. **Text file** (`results/*.txt`) - Human-readable detailed results
3. **Report** (`results/reports/benchmark_report.md`) - Summary with comparisons
4. **Plots** (`results/plots/*.png`) - Visual comparisons

## 7. Common Issues

### "Python not found"
Install Python 3:
- Download from python.org
- Or use Chocolatey: `choco install python`
- Add to PATH during installation

### "pandas not found"
```powershell
pip install -r requirements.txt
```

### "CMake not found"
- Download from cmake.org
- Or use Chocolatey: `choco install cmake`
- Or use Visual Studio Installer to add CMake tools

### Build fails with C++17 error
Make sure you have a modern compiler:
- GCC 7+
- Clang 5+
- MSVC 2017+

## 8. Customizing Benchmarks

Edit the source files and change these constants:

```cpp
constexpr size_t NUM_ITERATIONS = 100;   // Number of test runs
constexpr size_t NUM_ELEMENTS = 1000;    // Elements per test
```

Then rebuild:
```powershell
cd build
cmake --build . --config Release
cd ..
```

## 9. Next Steps

- Read [methodology.md](../docs/methodology.md) for details on benchmarking approach
- Customize benchmarks for your use case
- Compare results across different hardware
- Share results in your blog post!

## 10. Getting Help

If something doesn't work:
1. Check that you're in Release mode (`-DCMAKE_BUILD_TYPE=Release`)
2. Verify all dependencies are installed
3. Check the error messages carefully
4. Make sure you have a C++17 compatible compiler

For more details, see the main [README.md](../README.md).
