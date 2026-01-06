# Contributing to PMR Benchmark Suite

Thank you for your interest in contributing! This project aims to provide fair, reproducible benchmarks comparing PMR and standard STL containers.

## Ways to Contribute

### 1. Add New Benchmarks

To add a new benchmark scenario:

1. Create a new file: `src/benchmark_<name>.cpp`
2. Follow the existing pattern:
   - Include utility headers (`timer.hpp`, `statistics.hpp`)
   - Implement `Options` struct with `--quick` and `--csv` support
   - Create benchmark functions that return `Statistics`
   - Implement CSV and text output
3. Update `CMakeLists.txt` to build your benchmark
4. Run and verify your benchmark produces valid output
5. Submit a pull request

Example template:
```cpp
#include <iostream>
#include "../utils/timer.hpp"
#include "../utils/statistics.hpp"

Statistics benchmark_std_version(Options opts) {
    Timer timer;
    // ... benchmark code
    return Statistics::calculate(timer.measurements());
}

Statistics benchmark_pmr_version(Options opts, size_t& memory) {
    Timer timer;
    // ... benchmark code
    return Statistics::calculate(timer.measurements());
}

int main(int argc, char** argv) {
    Options opts;
    opts.parse(argc, argv);
    
    auto std_stats = benchmark_std_version(opts);
    auto pmr_stats = benchmark_pmr_version(opts, memory);
    
    // Print results...
}
```

### 2. Improve Existing Benchmarks

- Make benchmarks more realistic
- Add new test scenarios
- Improve statistical accuracy
- Fix compiler warnings
- Optimize code (while keeping it fair)

### 3. Improve Documentation

- Fix typos or unclear explanations
- Add examples or use cases
- Improve methodology documentation
- Add platform-specific notes

### 4. Report Issues

Found a problem? Please include:
- Operating system and version
- Compiler and version
- CMake version
- Full error message
- Steps to reproduce

### 5. Improve Visualization

- Add new plot types to `plot_results.py`
- Improve chart aesthetics
- Add interactive visualizations
- Generate PDF reports

## Development Guidelines

### Code Style

**C++:**
- Use C++17 features
- Follow existing naming conventions
- Add comments for complex logic
- Keep functions focused and small
- Use `const` and `constexpr` where appropriate

**Python:**
- Follow PEP 8
- Use type hints where helpful
- Add docstrings to functions
- Keep scripts simple and readable

### Benchmark Fairness

**DO:**
- ✅ Measure equivalent operations
- ✅ Use same optimization levels
- ✅ Include setup/teardown time consistently
- ✅ Use `volatile` to prevent optimization
- ✅ Report all metrics (not just favorable ones)

**DON'T:**
- ❌ Cherry-pick scenarios
- ❌ Use different algorithms
- ❌ Exclude initialization time for PMR
- ❌ Compare debug vs release builds

### Testing

Before submitting:

1. **Build successfully:**
   ```bash
   mkdir build && cd build
   cmake .. -DCMAKE_BUILD_TYPE=Release
   cmake --build .
   ```

2. **Run quick tests:**
   ```bash
   ./benchmark_vector --quick
   ./benchmark_string --quick
   # etc.
   ```

3. **Verify CSV output:**
   ```bash
   ./benchmark_vector --csv
   ```

4. **Check for warnings:**
   ```bash
   cmake .. -DCMAKE_CXX_FLAGS="-Wall -Wextra -Werror"
   ```

### Commit Messages

Use clear, descriptive commit messages:

```
Add benchmark for deque operations

- Implement std::deque vs pmr::deque comparison
- Add push_front and push_back scenarios
- Include CSV output support
- Update CMakeLists.txt
```

### Pull Request Process

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/my-feature`)
3. Make your changes
4. Test thoroughly
5. Commit with clear messages
6. Push to your fork
7. Open a pull request

In your PR description:
- Explain what you changed and why
- Include example output if relevant
- Reference any related issues

## Project Structure

```
pmr-benchmark/
├── src/               # Benchmark source files
│   ├── benchmark_*.cpp
│   └── utils/         # Utility headers
├── include/           # Common headers
├── scripts/           # Python scripts
├── docs/              # Documentation
├── results/           # Generated results (gitignored)
└── CMakeLists.txt     # Build configuration
```

## Questions?

- Open an issue for questions
- Tag issues appropriately
- Be respectful and constructive

## License

By contributing, you agree that your contributions will be licensed under the MIT License.

Thank you for helping make this project better!
