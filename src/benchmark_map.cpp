#include <iostream>
#include <map>
#include <memory_resource>
#include <iomanip>
#include <random>

#include "utils/timer.hpp"
#include "utils/memory_tracker.hpp"
#include "utils/statistics.hpp"
#include "test_data.hpp"

using namespace benchmark;

// Configuration
constexpr size_t NUM_ITERATIONS = 100;
constexpr size_t NUM_ELEMENTS = 500;
constexpr size_t BUFFER_SIZE = 256 * 1024; // 256KB

struct Options {
    bool quick_mode = false;
    bool csv_only = false;
    
    void parse(int argc, char** argv) {
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--quick") quick_mode = true;
            else if (arg == "--csv") csv_only = true;
        }
    }
};

/**
 * Benchmark std::map insert and lookup
 */
Statistics benchmark_std_map(Options opts) {
    Timer timer;
    size_t iterations = opts.quick_mode ? 10 : NUM_ITERATIONS;
    
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(0, NUM_ELEMENTS * 2);
    
    for (size_t iter = 0; iter < iterations; ++iter) {
        timer.start();
        
        std::map<int, SensorData> sensor_map;
        
        // Insert operations
        for (size_t i = 0; i < NUM_ELEMENTS; ++i) {
            int key = static_cast<int>(i);
            sensor_map.emplace(key, SensorData(key, 25.0 + i * 0.1, 101.3 + i * 0.01));
        }
        
        // Lookup operations
        int lookup_count = 0;
        for (size_t i = 0; i < NUM_ELEMENTS / 2; ++i) {
            int key = dist(rng) % NUM_ELEMENTS;
            auto it = sensor_map.find(key);
            if (it != sensor_map.end()) {
                lookup_count++;
            }
        }
        
        // Iterate
        double sum = 0.0;
        for (const auto& [key, data] : sensor_map) {
            sum += data.temperature;
        }
        
        // Prevent optimization
        volatile double sink = sum + lookup_count;
        (void)sink;
        
        timer.stop();
    }
    
    return Statistics::calculate(timer.measurements());
}

/**
 * Benchmark pmr::map with monotonic_buffer_resource
 */
Statistics benchmark_pmr_map(Options opts, size_t& peak_memory) {
    Timer timer;
    size_t iterations = opts.quick_mode ? 10 : NUM_ITERATIONS;
    
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(0, NUM_ELEMENTS * 2);
    
    for (size_t iter = 0; iter < iterations; ++iter) {
        char buffer[BUFFER_SIZE];
        std::pmr::monotonic_buffer_resource mbr(buffer, BUFFER_SIZE);
        
        timer.start();
        
        std::pmr::map<int, SensorData> sensor_map(&mbr);
        
        // Insert operations
        for (size_t i = 0; i < NUM_ELEMENTS; ++i) {
            int key = static_cast<int>(i);
            sensor_map.emplace(key, SensorData(key, 25.0 + i * 0.1, 101.3 + i * 0.01));
        }
        
        // Lookup operations
        int lookup_count = 0;
        for (size_t i = 0; i < NUM_ELEMENTS / 2; ++i) {
            int key = dist(rng) % NUM_ELEMENTS;
            auto it = sensor_map.find(key);
            if (it != sensor_map.end()) {
                lookup_count++;
            }
        }
        
        // Iterate
        double sum = 0.0;
        for (const auto& [key, data] : sensor_map) {
            sum += data.temperature;
        }
        
        // Prevent optimization
        volatile double sink = sum + lookup_count;
        (void)sink;
        
        timer.stop();
    }
    
    peak_memory = BUFFER_SIZE;
    return Statistics::calculate(timer.measurements());
}

/**
 * Benchmark string keys (more realistic scenario)
 */
Statistics benchmark_std_map_string_key(Options opts) {
    Timer timer;
    size_t iterations = opts.quick_mode ? 10 : NUM_ITERATIONS;
    
    for (size_t iter = 0; iter < iterations; ++iter) {
        timer.start();
        
        std::map<std::string, int> device_map;
        
        // Insert with string keys
        for (size_t i = 0; i < NUM_ELEMENTS; ++i) {
            std::string key = "Device_" + std::to_string(i);
            device_map[key] = static_cast<int>(i * 100);
        }
        
        // Lookup
        int sum = 0;
        for (size_t i = 0; i < NUM_ELEMENTS; i += 2) {
            std::string key = "Device_" + std::to_string(i);
            auto it = device_map.find(key);
            if (it != device_map.end()) {
                sum += it->second;
            }
        }
        
        // Prevent optimization
        volatile int sink = sum;
        (void)sink;
        
        timer.stop();
    }
    
    return Statistics::calculate(timer.measurements());
}

/**
 * Benchmark pmr::map with string keys
 */
Statistics benchmark_pmr_map_string_key(Options opts, size_t& peak_memory) {
    Timer timer;
    size_t iterations = opts.quick_mode ? 10 : NUM_ITERATIONS;
    
    for (size_t iter = 0; iter < iterations; ++iter) {
        char buffer[BUFFER_SIZE];
        std::pmr::monotonic_buffer_resource mbr(buffer, BUFFER_SIZE);
        
        timer.start();
        
        std::pmr::map<std::pmr::string, int> device_map(&mbr);
        
        // Insert with string keys
        for (size_t i = 0; i < NUM_ELEMENTS; ++i) {
            std::pmr::string key("Device_" + std::to_string(i), &mbr);
            device_map[key] = static_cast<int>(i * 100);
        }
        
        // Lookup
        int sum = 0;
        for (size_t i = 0; i < NUM_ELEMENTS; i += 2) {
            std::pmr::string key("Device_" + std::to_string(i), &mbr);
            auto it = device_map.find(key);
            if (it != device_map.end()) {
                sum += it->second;
            }
        }
        
        // Prevent optimization
        volatile int sink = sum;
        (void)sink;
        
        timer.stop();
    }
    
    peak_memory = BUFFER_SIZE;
    return Statistics::calculate(timer.measurements());
}

void print_header() {
    std::cout << "=== Map Operations Benchmark ===\n";
    std::cout << "Elements per iteration: " << NUM_ELEMENTS << "\n";
    std::cout << "Iterations: " << NUM_ITERATIONS << "\n\n";
}

void print_results(const std::string& name, const Statistics& stats, size_t memory = 0) {
    std::cout << name << ":\n";
    std::cout << "  Mean:       " << std::fixed << std::setprecision(2) 
              << stats.mean << " µs\n";
    std::cout << "  Min:        " << stats.min << " µs\n";
    std::cout << "  Max:        " << stats.max << " µs\n";
    std::cout << "  Median:     " << stats.median << " µs\n";
    std::cout << "  CV:         " << stats.cv << " %\n";
    if (memory > 0) {
        std::cout << "  Memory:     " << memory << " bytes\n";
    }
    std::cout << "\n";
}

void print_csv_output(const Statistics& std_int, const Statistics& pmr_int, size_t pmr_int_mem,
                     const Statistics& std_str, const Statistics& pmr_str, size_t pmr_str_mem) {
    std::cout << "benchmark,allocator,mean,min,max,median,stddev,p95,p99,cv_percent,memory_bytes\n";
    
    std::cout << std::fixed << std::setprecision(6);
    
    std::cout << "map_int_key,std_map,"
              << std_int.mean << "," << std_int.min << "," << std_int.max << ","
              << std_int.median << "," << std_int.stddev << "," << std_int.p95 << ","
              << std_int.p99 << "," << std_int.cv << ",0\n";
    
    std::cout << "map_int_key,pmr_map,"
              << pmr_int.mean << "," << pmr_int.min << "," << pmr_int.max << ","
              << pmr_int.median << "," << pmr_int.stddev << "," << pmr_int.p95 << ","
              << pmr_int.p99 << "," << pmr_int.cv << "," << pmr_int_mem << "\n";
    
    std::cout << "map_string_key,std_map,"
              << std_str.mean << "," << std_str.min << "," << std_str.max << ","
              << std_str.median << "," << std_str.stddev << "," << std_str.p95 << ","
              << std_str.p99 << "," << std_str.cv << ",0\n";
    
    std::cout << "map_string_key,pmr_map,"
              << pmr_str.mean << "," << pmr_str.min << "," << pmr_str.max << ","
              << pmr_str.median << "," << pmr_str.stddev << "," << pmr_str.p95 << ","
              << pmr_str.p99 << "," << pmr_str.cv << "," << pmr_str_mem << "\n";
}

int main(int argc, char** argv) {
    Options opts;
    opts.parse(argc, argv);
    
    if (!opts.csv_only) {
        print_header();
    }
    
    // Run benchmarks
    size_t pmr_int_mem = 0, pmr_str_mem = 0;
    
    auto std_int = benchmark_std_map(opts);
    auto pmr_int = benchmark_pmr_map(opts, pmr_int_mem);
    auto std_str = benchmark_std_map_string_key(opts);
    auto pmr_str = benchmark_pmr_map_string_key(opts, pmr_str_mem);
    
    if (opts.csv_only) {
        print_csv_output(std_int, pmr_int, pmr_int_mem, std_str, pmr_str, pmr_str_mem);
    } else {
        print_results("std::map<int, SensorData>", std_int);
        print_results("pmr::map<int, SensorData>", pmr_int, pmr_int_mem);
        print_results("std::map<string, int>", std_str);
        print_results("pmr::map<string, int>", pmr_str, pmr_str_mem);
        
        auto int_comp = Comparison::calculate(std_int, pmr_int, 0, pmr_int_mem);
        auto str_comp = Comparison::calculate(std_str, pmr_str, 0, pmr_str_mem);
        
        std::cout << "=== Integer Key: PMR vs STD ===\n";
        std::cout << int_comp.to_string() << "\n\n";
        
        std::cout << "=== String Key: PMR vs STD ===\n";
        std::cout << str_comp.to_string() << "\n\n";
    }
    
    return 0;
}
