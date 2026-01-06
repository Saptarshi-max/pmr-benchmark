# Benchmark Methodology

## Overview

This document describes the methodology used to benchmark PMR (Polymorphic Memory Resources) containers against standard STL containers. Our goal is to provide fair, reproducible, and meaningful performance comparisons for embedded systems and real-time applications.

## Benchmark Categories

### 1. Vector Operations (benchmark_vector.cpp)

**Purpose:** Test sequential container performance with dynamic growth

**Operations Tested:**
- `push_back()` operations with growing capacity
- Memory allocation patterns
- Cache locality effects

**Test Scenarios:**
- `std::vector<int>` with default allocator
- `pmr::vector<int>` with `monotonic_buffer_resource`
- `pmr::vector<int>` with `unsynchronized_pool_resource`

**Parameters:**
- Elements per iteration: 1,000
- Iterations: 100 (10 in quick mode)
- Buffer size: 4x element storage (to minimize reallocations)

### 2. String Operations (benchmark_string.cpp)

**Purpose:** Test string allocation and Small String Optimization (SSO) behavior

**Operations Tested:**
- String construction from literals
- String concatenation
- String copying
- SSO vs heap allocation threshold

**Test Scenarios:**
- Long strings (exceed SSO threshold)
- Short strings (within SSO threshold)
- String concatenation chains

**Parameters:**
- Operations per iteration: 500
- Iterations: 100

### 3. Map Operations (benchmark_map.cpp)

**Purpose:** Test associative container performance

**Operations Tested:**
- Insert (node allocation)
- Lookup (tree traversal)
- Iteration
- Key comparison overhead

**Test Scenarios:**
- `map<int, SensorData>` - integer keys
- `map<string, int>` - string keys (more realistic)

**Parameters:**
- Elements per iteration: 500
- Iterations: 100

### 4. Mixed Workload (benchmark_mixed.cpp)

**Purpose:** Simulate realistic embedded system scenarios

**Operations Tested:**
- Sensor data collection (vectors + maps)
- Message queue processing (strings + vectors)
- Multi-container workflows

**Scenarios:**
- 100 sensors, 50 readings each
- 200 messages with string payload processing

## Memory Resources

### Standard Allocator
- Uses global heap (`new`/`delete`)
- Thread-safe (with locking overhead)
- General-purpose allocation
- Fragmentation over time

### monotonic_buffer_resource
- Stack-allocated buffer (no heap calls)
- Extremely fast allocation (pointer bump)
- No deallocation until resource destroyed
- Best for scope-based lifetimes

### unsynchronized_pool_resource
- Pre-allocated pools by size class
- Faster than heap, slower than monotonic
- Supports deallocation and reuse
- Good for mixed allocation patterns

## Metrics Collected

### Timing Metrics
- **Mean:** Average execution time
- **Min:** Best-case performance
- **Max:** Worst-case performance
- **Median:** Typical performance (50th percentile)
- **P95/P99:** Tail latency (95th/99th percentile)
- **StdDev:** Variance in timing
- **CV (Coefficient of Variation):** Normalized variance (%)

### Memory Metrics
- **Peak Memory:** Maximum memory used
- **Allocation Count:** Number of heap allocations
- **Buffer Size:** Pre-allocated PMR buffer size

## Statistical Analysis

### Why Multiple Iterations?

We run each benchmark 100 times to:
1. Average out system noise
2. Detect variance and outliers
3. Calculate reliable percentiles
4. Identify performance stability

### Coefficient of Variation (CV)

CV = (stddev / mean) × 100%

- **Low CV (< 10%):** Deterministic, predictable
- **Medium CV (10-50%):** Some variability
- **High CV (> 50%):** Unpredictable, bursty

PMR typically shows much lower CV due to:
- No heap fragmentation
- No allocator locks
- Predictable allocation patterns

### Percentiles

- **P95:** 95% of operations complete within this time
- **P99:** 99% of operations complete within this time
- **Max:** Absolute worst case

For real-time systems, P99 and Max are often more important than mean.

## Fair Comparison Guidelines

### What We Do
✅ Use same compiler optimization flags (-O3)
✅ Same data structures and algorithms
✅ Same number of elements and operations
✅ Measure equivalent work
✅ Include setup/teardown time consistently
✅ Use volatile sinks to prevent optimization

### What We Avoid
❌ Cherry-picking favorable scenarios
❌ Using debug builds
❌ Comparing different algorithms
❌ Excluding PMR buffer allocation time
❌ Measuring only best-case scenarios

## Reproducibility

### Compiler Settings
```cmake
-O3                  # Maximum optimization
-march=native        # Use CPU-specific instructions
-DNDEBUG            # Disable assertions
-std=c++17          # C++17 for PMR support
```

### System Requirements
- Modern CPU (2015+)
- At least 4GB RAM
- Minimal background processes
- Consistent CPU governor (performance mode recommended)

### Running Benchmarks

**Quick Test (10 iterations):**
```bash
./benchmark_vector --quick
```

**Full Benchmark (100 iterations):**
```bash
./benchmark_vector
```

**CSV Output Only:**
```bash
./benchmark_vector --csv > results.csv
```

### Multiple Runs for Significance

For publication-quality results:
```bash
for i in {1..5}; do
    ./benchmark_vector --csv > run_$i.csv
    sleep 2  # Cool down between runs
done
```

Then aggregate results (median of medians).

## Interpreting Results

### Speedup
```
Speedup = baseline_mean / test_mean
```
- Speedup > 1.0 means faster
- Speedup of 2.0 means 2x faster
- Speedup of 0.5 means 2x slower

### Determinism Improvement
```
Determinism = baseline_CV / test_CV
```
- Higher value means more predictable
- 10x determinism means 1/10th the variance
- Critical for real-time systems

### Memory Efficiency
```
Memory Ratio = baseline_memory / test_memory
```
- Ratio > 1.0 means less memory used
- PMR often uses fixed buffer (known max)
- STD uses dynamic heap (unbounded growth)

## Limitations and Caveats

### PMR Advantages
- Pre-allocated buffer fits in cache
- No heap calls during execution
- No fragmentation
- Deterministic timing

### PMR Disadvantages
- Must estimate buffer size upfront
- No shrinking (monotonic only grows)
- Limited to scope-based lifetimes
- Requires C++17 compiler support

### When Results May Vary
- Different CPU architectures
- Different compiler versions
- Different OS memory managers
- System load and background processes
- CPU frequency scaling enabled
- Thermal throttling

## Best Practices for Benchmarking

1. **Close background applications**
2. **Disable CPU frequency scaling** (if possible)
3. **Run multiple times** and take median
4. **Use Release build** with optimizations
5. **Prevent compiler optimization** of benchmark code
6. **Measure complete operations** (including setup)
7. **Report all metrics** (not just mean)
8. **Document test environment** (CPU, RAM, OS, compiler)

## Hardware Used for Reference Results

Example specification (update for your system):
```
CPU:       Intel Core i7-10700K @ 3.8GHz
RAM:       32GB DDR4-3200
OS:        Ubuntu 22.04 LTS
Compiler:  GCC 11.3.0
```

## References

- [C++17 PMR Documentation](https://en.cppreference.com/w/cpp/memory/memory_resource)
- [Embedded C++ Performance Guide](https://embeddedartistry.com/)
- [How to Benchmark Code](https://github.com/google/benchmark/blob/main/docs/user_guide.md)
- [Statistical Analysis for Performance](https://www.brendangregg.com/blog/2020-04-23/systems-performance-2nd-edition.html)

## Changelog

- **2026-01-06:** Initial methodology document
- Future updates will be tracked here

---

For questions or improvements to this methodology, please open an issue or pull request.
