#include <iostream>
#include <vector>
#include <memory_resource>
#include <cstring>
#include <iomanip>

#include "utils/timer.hpp"
#include "utils/memory_tracker.hpp"
#include "utils/statistics.hpp"
#include "test_data.hpp"

using namespace benchmark;

// Configuration
constexpr size_t NUM_ITERATIONS = 100;
constexpr size_t NUM_ELEMENTS = 1000;
// Buffer must hold both old and new allocations during vector growth (realloc
// copies into new space before freeing old). Also needs headroom for
// pool_resource internal metadata. 256KB is generous for 1000 ints but
// ensures null_memory_resource upstream never triggers.
constexpr size_t BUFFER_SIZE = 256 * 1024;

// Command line options
struct Options {
    bool quick_mode = false;
    bool csv_only = false;
    
    void parse(int argc, char** argv) {
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--quick") {
                quick_mode = true;
            } else if (arg == "--csv") {
                csv_only = true;
            }
        }
    }
};

/**
 * Benchmark std::vector with default allocator
 */
Statistics benchmark_std_vector(Options opts) {
    Timer timer;
    MemoryTracker tracker;
    
    size_t iterations = opts.quick_mode ? 10 : NUM_ITERATIONS;
    
    for (size_t iter = 0; iter < iterations; ++iter) {
        timer.start();
        
        std::vector<int, TrackingAllocator<int>> vec((TrackingAllocator<int>(tracker)));
        
        for (size_t i = 0; i < NUM_ELEMENTS; ++i) {
            vec.push_back(static_cast<int>(i));
        }
        
        // Prevent optimization
        volatile int sink = vec[NUM_ELEMENTS / 2];
        (void)sink;
        
        timer.stop();
    }
    
    return Statistics::calculate(timer.measurements());
}

/**
 * Benchmark std::vector with reserve() — isolates push_back from reallocation
 */
Statistics benchmark_std_vector_reserved(Options opts) {
    Timer timer;
    MemoryTracker tracker;
    
    size_t iterations = opts.quick_mode ? 10 : NUM_ITERATIONS;
    
    for (size_t iter = 0; iter < iterations; ++iter) {
        timer.start();
        
        std::vector<int, TrackingAllocator<int>> vec((TrackingAllocator<int>(tracker)));
        vec.reserve(NUM_ELEMENTS);
        
        for (size_t i = 0; i < NUM_ELEMENTS; ++i) {
            vec.push_back(static_cast<int>(i));
        }
        
        // Prevent optimization
        volatile int sink = vec[NUM_ELEMENTS / 2];
        (void)sink;
        
        timer.stop();
    }
    
    return Statistics::calculate(timer.measurements());
}

/**
 * Benchmark pmr::vector with monotonic_buffer_resource
 */
Statistics benchmark_pmr_monotonic(Options opts, size_t& peak_memory) {
    Timer timer;
    
    size_t iterations = opts.quick_mode ? 10 : NUM_ITERATIONS;
    
    for (size_t iter = 0; iter < iterations; ++iter) {
        // Pre-allocate buffer; use null upstream so exhaustion throws
        // instead of silently falling back to global heap.
        char buffer[BUFFER_SIZE];
        std::pmr::monotonic_buffer_resource mbr(
            buffer, BUFFER_SIZE, std::pmr::null_memory_resource());
        
        timer.start();
        
        std::pmr::vector<int> vec(&mbr);
        vec.reserve(NUM_ELEMENTS);
        
        for (size_t i = 0; i < NUM_ELEMENTS; ++i) {
            vec.push_back(static_cast<int>(i));
        }
        
        // Prevent optimization
        volatile int sink = vec[NUM_ELEMENTS / 2];
        (void)sink;
        
        timer.stop();
    }
    
    peak_memory = BUFFER_SIZE;
    return Statistics::calculate(timer.measurements());
}

/**
 * Benchmark pmr::vector with unsynchronized_pool_resource
 */
Statistics benchmark_pmr_pool(Options opts, size_t& peak_memory) {
    Timer timer;
    
    size_t iterations = opts.quick_mode ? 10 : NUM_ITERATIONS;
    
    for (size_t iter = 0; iter < iterations; ++iter) {
        char buffer[BUFFER_SIZE];
        std::pmr::monotonic_buffer_resource mbr(
            buffer, BUFFER_SIZE, std::pmr::null_memory_resource());
        std::pmr::unsynchronized_pool_resource pool(&mbr);
        
        timer.start();
        
        std::pmr::vector<int> vec(&pool);
        vec.reserve(NUM_ELEMENTS);
        
        for (size_t i = 0; i < NUM_ELEMENTS; ++i) {
            vec.push_back(static_cast<int>(i));
        }
        
        // Prevent optimization
        volatile int sink = vec[NUM_ELEMENTS / 2];
        (void)sink;
        
        timer.stop();
    }
    
    peak_memory = BUFFER_SIZE;
    return Statistics::calculate(timer.measurements());
}

void print_header() {
    std::cout << "=== Vector Push_Back Benchmark ===\n";
    std::cout << "Elements per iteration: " << NUM_ELEMENTS << "\n";
    std::cout << "Iterations: " << NUM_ITERATIONS << "\n";
    std::cout << "\n";
}

void print_results(const std::string& name, const Statistics& stats, size_t memory = 0) {
    std::cout << name << ":\n";
    std::cout << "  Mean:       " << std::fixed << std::setprecision(2) 
              << stats.mean << " µs\n";
    std::cout << "  Min:        " << stats.min << " µs\n";
    std::cout << "  Max:        " << stats.max << " µs\n";
    std::cout << "  Median:     " << stats.median << " µs\n";
    std::cout << "  Stddev:     " << stats.stddev << " µs\n";
    std::cout << "  P95:        " << stats.p95 << " µs\n";
    std::cout << "  P99:        " << stats.p99 << " µs\n";
    std::cout << "  CV:         " << stats.cv << " %\n";
    if (memory > 0) {
        std::cout << "  Memory:     " << memory << " bytes\n";
    }
    std::cout << "\n";
}

void print_csv_output(const Statistics& std_stats, 
                     const Statistics& mono_stats, size_t mono_mem,
                     const Statistics& pool_stats, size_t pool_mem) {
    std::cout << "benchmark,allocator,mean,min,max,median,stddev,p95,p99,cv_percent,memory_bytes\n";
    
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "vector_push_back,std_vector,"
              << std_stats.mean << ","
              << std_stats.min << ","
              << std_stats.max << ","
              << std_stats.median << ","
              << std_stats.stddev << ","
              << std_stats.p95 << ","
              << std_stats.p99 << ","
              << std_stats.cv << ","
              << "0\n";
    
    std::cout << "vector_push_back,pmr_monotonic,"
              << mono_stats.mean << ","
              << mono_stats.min << ","
              << mono_stats.max << ","
              << mono_stats.median << ","
              << mono_stats.stddev << ","
              << mono_stats.p95 << ","
              << mono_stats.p99 << ","
              << mono_stats.cv << ","
              << mono_mem << "\n";
    
    std::cout << "vector_push_back,pmr_pool,"
              << pool_stats.mean << ","
              << pool_stats.min << ","
              << pool_stats.max << ","
              << pool_stats.median << ","
              << pool_stats.stddev << ","
              << pool_stats.p95 << ","
              << pool_stats.p99 << ","
              << pool_stats.cv << ","
              << pool_mem << "\n";
}

int main(int argc, char** argv) {
    Options opts;
    opts.parse(argc, argv);
    
    if (!opts.csv_only) {
        print_header();
    }
    
    // Run benchmarks
    size_t mono_mem = 0, pool_mem = 0;
    
    auto std_stats = benchmark_std_vector(opts);
    auto mono_stats = benchmark_pmr_monotonic(opts, mono_mem);
    auto pool_stats = benchmark_pmr_pool(opts, pool_mem);
    
    if (opts.csv_only) {
        print_csv_output(std_stats, mono_stats, mono_mem, pool_stats, pool_mem);
    } else {
        // Print detailed results
        print_results("std::vector (default allocator)", std_stats);
        print_results("pmr::vector (monotonic_buffer)", mono_stats, mono_mem);
        print_results("pmr::vector (pool_resource)", pool_stats, pool_mem);
        
        // Print comparisons
        auto mono_comp = Comparison::calculate(std_stats, mono_stats, 0, mono_mem);
        auto pool_comp = Comparison::calculate(std_stats, pool_stats, 0, pool_mem);
        
        std::cout << "=== PMR Monotonic vs STD ===\n";
        std::cout << mono_comp.to_string() << "\n\n";
        
        std::cout << "=== PMR Pool vs STD ===\n";
        std::cout << pool_comp.to_string() << "\n\n";
    }
    
    return 0;
}
