# PMR Benchmark Project - Status & Overview

## ✅ Project Complete!

This repository is now a complete, production-ready benchmark suite for comparing C++17 PMR (Polymorphic Memory Resources) containers against standard STL containers.

## 📁 What's Included

### Core Benchmarks (4 complete)
1. **[benchmark_vector.cpp](src/benchmark_vector.cpp)** - Vector push_back operations
   - std::vector vs pmr::vector
   - Monotonic buffer and pool resources
   - 100 iterations, 1000 elements each

2. **[benchmark_string.cpp](src/benchmark_string.cpp)** - String operations
   - Construction, concatenation, copying
   - SSO (Small String Optimization) analysis
   - std::string vs pmr::string

3. **[benchmark_map.cpp](src/benchmark_map.cpp)** - Associative containers
   - Integer and string keys
   - Insert, lookup, iteration
   - std::map vs pmr::map

4. **[benchmark_mixed.cpp](src/benchmark_mixed.cpp)** - Realistic workloads
   - Sensor data collection
   - Message queue processing
   - Multi-container scenarios

### Utility Infrastructure
- **[timer.hpp](src/utils/timer.hpp)** - High-resolution timing (µs precision)
- **[memory_tracker.hpp](src/utils/memory_tracker.hpp)** - Memory allocation tracking
- **[statistics.hpp](src/utils/statistics.hpp)** - Statistical analysis (mean, median, P95, P99, CV)
- **[test_data.hpp](include/test_data.hpp)** - Common test data structures

### Scripts & Automation
- **[run_benchmarks.sh](scripts/run_benchmarks.sh)** - Bash script (Linux/macOS)
- **[build_and_run.ps1](scripts/build_and_run.ps1)** - PowerShell script (Windows)
- **[generate_report.py](scripts/generate_report.py)** - Markdown report generator
- **[plot_results.py](scripts/plot_results.py)** - Visualization generator

### Documentation
- **[README.md](README.md)** - Main project documentation
- **[methodology.md](docs/methodology.md)** - Detailed benchmarking methodology
- **[QUICKSTART.md](docs/QUICKSTART.md)** - Quick start guide
- **[CONTRIBUTING.md](CONTRIBUTING.md)** - Contribution guidelines

### Build & Configuration
- **[CMakeLists.txt](CMakeLists.txt)** - CMake build configuration
- **[requirements.txt](requirements.txt)** - Python dependencies
- **[.gitignore](.gitignore)** - Git ignore rules
- **[LICENSE](LICENSE)** - MIT License

### CI/CD
- **[.github/workflows/benchmark.yml](.github/workflows/benchmark.yml)** - GitHub Actions workflow

## 🎯 Features

### Benchmark Features
✅ Multiple PMR memory resources (monotonic_buffer, pool)  
✅ Fair comparison methodology  
✅ Statistical rigor (100 iterations by default)  
✅ Quick test mode (--quick flag)  
✅ CSV export (--csv flag)  
✅ Memory usage tracking  
✅ Determinism analysis (CV%)  

### Output Features
✅ Human-readable text reports  
✅ CSV data for analysis  
✅ Markdown summary reports  
✅ PNG visualization plots  
✅ Performance comparison charts  
✅ Percentile distributions  

### Developer Features
✅ Cross-platform (Windows/Linux/macOS)  
✅ CMake build system  
✅ C++17 standard  
✅ No external C++ dependencies  
✅ Simple Python dependencies  

## 🚀 Quick Start

### 1. Build
```powershell
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
cd ..
```

### 2. Run All Benchmarks
```powershell
.\scripts\build_and_run.ps1
```

### 3. View Results
```powershell
type results\reports\benchmark_report.md
```

## 📊 What You Get

After running benchmarks, you'll find:

```
results/
├── raw/
│   ├── vector.csv          # Raw CSV data
│   ├── string.csv
│   ├── map.csv
│   └── mixed.csv
├── reports/
│   └── benchmark_report.md # Summary report
├── plots/
│   ├── vector_push_back_comparison.png
│   ├── vector_push_back_percentiles.png
│   ├── string_concat_comparison.png
│   └── speedup_summary.png
├── benchmark_vector.txt    # Detailed text output
├── benchmark_string.txt
├── benchmark_map.txt
└── benchmark_mixed.txt
```

## 📈 Example Results

Typical speedup you might see:
- **Vector operations**: 2-3x faster with PMR
- **String operations**: 1.5-2x faster with PMR
- **Map operations**: 1.5-2.5x faster with PMR
- **Determinism**: 10-50x improvement (lower CV%)

## 🎓 Use Cases

### For Blog Posts
- Generate graphs and tables
- Extract specific metrics
- Compare different scenarios
- Demonstrate PMR benefits

### For Research
- Reproducible benchmarks
- Statistical significance
- Multiple runs and aggregation
- Platform comparison

### For Embedded Development
- Evaluate PMR for your platform
- Determine buffer sizes needed
- Analyze determinism requirements
- Compare allocator strategies

## 🛠️ Customization

### Change Iteration Count
Edit `src/benchmark_*.cpp`:
```cpp
constexpr size_t NUM_ITERATIONS = 100;  // Change this
```

### Change Element Count
```cpp
constexpr size_t NUM_ELEMENTS = 1000;   // Change this
```

### Change Buffer Size
```cpp
constexpr size_t BUFFER_SIZE = 128 * 1024;  // Change this
```

Then rebuild:
```bash
cd build
cmake --build . --config Release
```

## ✨ Next Steps

### Immediate Use
1. ✅ Build and run benchmarks
2. ✅ Generate reports and plots
3. ✅ Use results in your blog post
4. ✅ Share repository link

### Future Enhancements
- [ ] Add deque benchmarks
- [ ] Add unordered_map benchmarks
- [ ] Add custom allocator benchmarks
- [ ] Add fragmentation simulation
- [ ] Add embedded CPU simulation
- [ ] Add thread safety benchmarks
- [ ] Add memory pool benchmarks

### Community
- Star the repository ⭐
- Share with others
- Report issues
- Contribute improvements
- Add your own benchmarks

## 📝 Citation

If you use this in your blog or research:

```
PMR vs STD Containers Benchmark Suite
GitHub: https://github.com/yourusername/pmr-benchmark
License: MIT
```

## 🙏 Acknowledgments

Built with:
- C++17 standard library
- CMake build system
- Python (pandas, matplotlib, numpy)
- GitHub Actions

## 📧 Contact

For questions, issues, or contributions:
- Open a GitHub issue
- Submit a pull request
- Check the documentation

---

**Status**: ✅ Production Ready  
**Last Updated**: January 6, 2026  
**Version**: 1.0.0  

Happy Benchmarking! 🚀
