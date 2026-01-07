# Benchmark Methodology

## What We Test

### Benchmarks
- **Vector**: `push_back()` with 1000 elements, 100 iterations
- **String**: Concatenation and SSO behavior, 500 operations
- **Map**: Insert/lookup with int and string keys, 500 elements
- **Mixed**: Sensor data and message queues (realistic workloads)

### Memory Resources
- **std::allocator** - Standard heap
- **pmr::monotonic_buffer** - Stack buffer, no deallocation
- **pmr::pool** - Pre-allocated pools

## Metrics

- **Mean/Median** - Average and typical performance
- **P95/P99** - Tail latency (95th/99th percentile)
- **CV%** - Coefficient of variation (lower = more consistent)
- **Min/Max** - Best and worst case

## Why PMR?

**Advantages:**
- Faster allocation (no heap calls)
- More consistent timing (lower CV)
- Better cache locality

**Disadvantages:**
- Must pre-allocate buffer
- Slower than std in some cases
- Requires C++17

## Running

```bash
# Quick test (10 iterations)
./benchmark_vector --quick

# Full test (100 iterations)
./benchmark_vector

# CSV output
./benchmark_vector --csv > results.csv
```

## Fair Comparison

✅ Same optimization flags (-O3)  
✅ Same data and operations  
✅ Include all setup time  
❌ No cherry-picking scenarios
