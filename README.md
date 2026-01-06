# PMR vs STD Containers Benchmark

Performance comparison between `std::pmr` containers and standard STL containers.

## Requirements

- C++17 compiler
- CMake 3.15+
- Python 3.8+ with pandas and matplotlib

```bash
pip install pandas matplotlib numpy
```

## Build

**Windows:**
```powershell
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

**Linux:**
```bash
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

## Run

**Windows (automated):**
```powershell
.\scripts\build_and_run.ps1
```

**Windows (manual):**
```powershell
cd build\Release
.\benchmark_vector.exe --csv > ..\..\results\raw\vector_results.csv
.\benchmark_string.exe --csv > ..\..\results\raw\string_results.csv
.\benchmark_map.exe --csv > ..\..\results\raw\map_results.csv
.\benchmark_mixed.exe --csv > ..\..\results\raw\mixed_results.csv
```

**Linux:**
```bash
cd build
./benchmark_vector --csv > ../results/raw/vector_results.csv
./benchmark_string --csv > ../results/raw/string_results.csv
./benchmark_map --csv > ../results/raw/map_results.csv
./benchmark_mixed --csv > ../results/raw/mixed_results.csv
```

## Generate Reports

```bash
python scripts/generate_report.py
python scripts/plot_results.py
```

Results in `results/reports/` and `results/plots/`.

## What's Tested

- **Vector**: push/pop, random access, sorting
- **String**: concatenation, copying, SSO behavior
- **Map**: insert/lookup/delete with int and string keys
- **Mixed**: sensor data collection, message queues

## Memory Resources

- `std::allocator` - standard allocator
- `std::pmr::monotonic_buffer_resource` - no deallocation
- `std::pmr::unsynchronized_pool_resource` - pooled allocation

## License

MIT
