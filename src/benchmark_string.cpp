#include <iostream>
#include <string>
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
constexpr size_t NUM_OPERATIONS = 500;
constexpr size_t BUFFER_SIZE = 128 * 1024; // 128KB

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
 * Benchmark std::string operations
 */
Statistics benchmark_std_string(Options opts) {
    Timer timer;
    size_t iterations = opts.quick_mode ? 10 : NUM_ITERATIONS;
    
    for (size_t iter = 0; iter < iterations; ++iter) {
        timer.start();
        
        std::vector<std::string> strings;
        
        // String construction and concatenation
        for (size_t i = 0; i < NUM_OPERATIONS; ++i) {
            std::string s1 = "Sensor_";
            std::string s2 = std::to_string(i);
            std::string result = s1 + s2 + "_data";
            strings.push_back(result);
        }
        
        // String copying
        std::vector<std::string> copies;
        for (const auto& s : strings) {
            copies.push_back(s);
        }
        
        // Prevent optimization
        volatile size_t sink = copies.size();
        (void)sink;
        
        timer.stop();
    }
    
    return Statistics::calculate(timer.measurements());
}

/**
 * Benchmark pmr::string with monotonic_buffer_resource
 */
Statistics benchmark_pmr_string(Options opts, size_t& peak_memory) {
    Timer timer;
    size_t iterations = opts.quick_mode ? 10 : NUM_ITERATIONS;
    
    for (size_t iter = 0; iter < iterations; ++iter) {
        char buffer[BUFFER_SIZE];
        std::pmr::monotonic_buffer_resource mbr(buffer, BUFFER_SIZE);
        
        timer.start();
        
        std::pmr::vector<std::pmr::string> strings(&mbr);
        
        // String construction and concatenation
        for (size_t i = 0; i < NUM_OPERATIONS; ++i) {
            std::pmr::string s1("Sensor_", &mbr);
            std::pmr::string s2(std::to_string(i), &mbr);
            std::pmr::string result(s1, &mbr);
            result += s2;
            result += "_data";
            strings.push_back(std::move(result));
        }
        
        // String copying
        std::pmr::vector<std::pmr::string> copies(&mbr);
        for (const auto& s : strings) {
            copies.push_back(s);
        }
        
        // Prevent optimization
        volatile size_t sink = copies.size();
        (void)sink;
        
        timer.stop();
    }
    
    peak_memory = BUFFER_SIZE;
    return Statistics::calculate(timer.measurements());
}

/**
 * Benchmark small string optimization behavior
 */
Statistics benchmark_sso(Options opts, bool use_pmr) {
    Timer timer;
    size_t iterations = opts.quick_mode ? 10 : NUM_ITERATIONS;
    
    for (size_t iter = 0; iter < iterations; ++iter) {
        char buffer[BUFFER_SIZE];
        std::pmr::monotonic_buffer_resource mbr(buffer, BUFFER_SIZE);
        
        timer.start();
        
        if (use_pmr) {
            std::pmr::vector<std::pmr::string> strings(&mbr);
            
            // Short strings (likely SSO)
            for (size_t i = 0; i < NUM_OPERATIONS; ++i) {
                strings.emplace_back("Short");
            }
            
            volatile size_t sink = strings.size();
            (void)sink;
        } else {
            std::vector<std::string> strings;
            
            // Short strings (likely SSO)
            for (size_t i = 0; i < NUM_OPERATIONS; ++i) {
                strings.emplace_back("Short");
            }
            
            volatile size_t sink = strings.size();
            (void)sink;
        }
        
        timer.stop();
    }
    
    return Statistics::calculate(timer.measurements());
}

void print_header() {
    std::cout << "=== String Operations Benchmark ===\n";
    std::cout << "Operations per iteration: " << NUM_OPERATIONS << "\n";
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

void print_csv_output(const Statistics& std_stats,
                     const Statistics& pmr_stats, size_t pmr_mem,
                     const Statistics& std_sso, const Statistics& pmr_sso) {
    std::cout << "benchmark,allocator,mean,min,max,median,stddev,p95,p99,cv_percent,memory_bytes\n";
    
    std::cout << std::fixed << std::setprecision(6);
    
    // Concatenation benchmark
    std::cout << "string_concat,std_string,"
              << std_stats.mean << "," << std_stats.min << "," << std_stats.max << ","
              << std_stats.median << "," << std_stats.stddev << "," << std_stats.p95 << ","
              << std_stats.p99 << "," << std_stats.cv << ",0\n";
    
    std::cout << "string_concat,pmr_string,"
              << pmr_stats.mean << "," << pmr_stats.min << "," << pmr_stats.max << ","
              << pmr_stats.median << "," << pmr_stats.stddev << "," << pmr_stats.p95 << ","
              << pmr_stats.p99 << "," << pmr_stats.cv << "," << pmr_mem << "\n";
    
    // SSO benchmark
    std::cout << "string_sso,std_string,"
              << std_sso.mean << "," << std_sso.min << "," << std_sso.max << ","
              << std_sso.median << "," << std_sso.stddev << "," << std_sso.p95 << ","
              << std_sso.p99 << "," << std_sso.cv << ",0\n";
    
    std::cout << "string_sso,pmr_string,"
              << pmr_sso.mean << "," << pmr_sso.min << "," << pmr_sso.max << ","
              << pmr_sso.median << "," << pmr_sso.stddev << "," << pmr_sso.p95 << ","
              << pmr_sso.p99 << "," << pmr_sso.cv << ",0\n";
}

int main(int argc, char** argv) {
    Options opts;
    opts.parse(argc, argv);
    
    if (!opts.csv_only) {
        print_header();
    }
    
    // Run benchmarks
    size_t pmr_mem = 0;
    
    auto std_stats = benchmark_std_string(opts);
    auto pmr_stats = benchmark_pmr_string(opts, pmr_mem);
    auto std_sso = benchmark_sso(opts, false);
    auto pmr_sso = benchmark_sso(opts, true);
    
    if (opts.csv_only) {
        print_csv_output(std_stats, pmr_stats, pmr_mem, std_sso, pmr_sso);
    } else {
        print_results("std::string (concatenation)", std_stats);
        print_results("pmr::string (concatenation)", pmr_stats, pmr_mem);
        print_results("std::string (SSO - short strings)", std_sso);
        print_results("pmr::string (SSO - short strings)", pmr_sso);
        
        auto concat_comp = Comparison::calculate(std_stats, pmr_stats, 0, pmr_mem);
        auto sso_comp = Comparison::calculate(std_sso, pmr_sso);
        
        std::cout << "=== Concatenation: PMR vs STD ===\n";
        std::cout << concat_comp.to_string() << "\n\n";
        
        std::cout << "=== SSO: PMR vs STD ===\n";
        std::cout << sso_comp.to_string() << "\n\n";
    }
    
    return 0;
}
