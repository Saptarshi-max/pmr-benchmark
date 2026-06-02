#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <memory_resource>
#include <iomanip>
#include <random>

#include "utils/timer.hpp"
#include "utils/memory_tracker.hpp"
#include "utils/statistics.hpp"
#include "test_data.hpp"

using namespace benchmark;

// Configuration
constexpr size_t NUM_ITERATIONS = 50;
constexpr size_t NUM_SENSORS = 100;
constexpr size_t NUM_READINGS = 50;
constexpr size_t BUFFER_SIZE = 512 * 1024; // 512KB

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
 * Simulate sensor data collection workload with std containers
 */
Statistics benchmark_sensor_collection_std(Options opts) {
    Timer timer;
    size_t iterations = opts.quick_mode ? 10 : NUM_ITERATIONS;
    
    std::mt19937 rng(42);
    std::uniform_real_distribution<double> temp_dist(20.0, 30.0);
    std::uniform_real_distribution<double> pressure_dist(100.0, 102.0);
    
    for (size_t iter = 0; iter < iterations; ++iter) {
        timer.start();
        
        // Create sensor registry
        std::map<int, std::string> sensor_names;
        for (size_t i = 0; i < NUM_SENSORS; ++i) {
            sensor_names[static_cast<int>(i)] = "Sensor_" + std::to_string(i);
        }
        
        // Collect readings
        std::vector<SensorData> readings;
        readings.reserve(NUM_READINGS * NUM_SENSORS);
        for (size_t i = 0; i < NUM_READINGS; ++i) {
            for (size_t s = 0; s < NUM_SENSORS; ++s) {
                int id = static_cast<int>(s);
                double temp = temp_dist(rng);
                double pressure = pressure_dist(rng);
                readings.emplace_back(id, temp, pressure);
            }
        }
        
        // Process readings - calculate averages per sensor
        std::map<int, std::vector<double>> sensor_temps;
        for (const auto& reading : readings) {
            sensor_temps[reading.id].push_back(reading.temperature);
        }
        
        // Calculate statistics
        double total_avg = 0.0;
        for (const auto& [id, temps] : sensor_temps) {
            double sum = 0.0;
            for (double t : temps) {
                sum += t;
            }
            total_avg += sum / temps.size();
        }
        
        // Prevent optimization
        volatile double sink = total_avg;
        (void)sink;
        
        timer.stop();
    }
    
    return Statistics::calculate(timer.measurements());
}

/**
 * Simulate sensor data collection workload with pmr containers
 */
Statistics benchmark_sensor_collection_pmr(Options opts, size_t& peak_memory) {
    Timer timer;
    size_t iterations = opts.quick_mode ? 10 : NUM_ITERATIONS;
    
    std::mt19937 rng(42);
    std::uniform_real_distribution<double> temp_dist(20.0, 30.0);
    std::uniform_real_distribution<double> pressure_dist(100.0, 102.0);
    
    for (size_t iter = 0; iter < iterations; ++iter) {
        char buffer[BUFFER_SIZE];
        std::pmr::monotonic_buffer_resource mbr(
            buffer, BUFFER_SIZE, std::pmr::null_memory_resource());
        
        timer.start();
        
        // Create sensor registry
        std::pmr::map<int, std::pmr::string> sensor_names(&mbr);
        for (size_t i = 0; i < NUM_SENSORS; ++i) {
            sensor_names[static_cast<int>(i)] = 
                std::pmr::string("Sensor_" + std::to_string(i), &mbr);
        }
        
        // Collect readings
        std::pmr::vector<SensorData> readings(&mbr);
        readings.reserve(NUM_READINGS * NUM_SENSORS);
        for (size_t i = 0; i < NUM_READINGS; ++i) {
            for (size_t s = 0; s < NUM_SENSORS; ++s) {
                int id = static_cast<int>(s);
                double temp = temp_dist(rng);
                double pressure = pressure_dist(rng);
                readings.emplace_back(id, temp, pressure);
            }
        }
        
        // Process readings
        std::pmr::map<int, std::pmr::vector<double>> sensor_temps(&mbr);
        for (const auto& reading : readings) {
            sensor_temps[reading.id].push_back(reading.temperature);
        }
        
        // Calculate statistics
        double total_avg = 0.0;
        for (const auto& [id, temps] : sensor_temps) {
            double sum = 0.0;
            for (double t : temps) {
                sum += t;
            }
            total_avg += sum / temps.size();
        }
        
        // Prevent optimization
        volatile double sink = total_avg;
        (void)sink;
        
        timer.stop();
    }
    
    peak_memory = BUFFER_SIZE;
    return Statistics::calculate(timer.measurements());
}

/**
 * Simulate message queue processing with std containers
 */
Statistics benchmark_message_queue_std(Options opts) {
    Timer timer;
    size_t iterations = opts.quick_mode ? 10 : NUM_ITERATIONS;
    
    constexpr size_t NUM_MESSAGES = 200;
    
    for (size_t iter = 0; iter < iterations; ++iter) {
        timer.start();
        
        std::vector<std::string> message_queue;
        message_queue.reserve(NUM_MESSAGES);
        
        // Enqueue messages
        for (size_t i = 0; i < NUM_MESSAGES; ++i) {
            std::string msg = "Message_" + std::to_string(i) + "_Content_Data";
            message_queue.push_back(msg);
        }
        
        // Process messages (create responses)
        std::map<int, std::string> responses;
        for (size_t i = 0; i < message_queue.size(); ++i) {
            std::string response = "Response_to_" + message_queue[i];
            responses[static_cast<int>(i)] = response;
        }
        
        // Count processed
        volatile size_t sink = responses.size();
        (void)sink;
        
        timer.stop();
    }
    
    return Statistics::calculate(timer.measurements());
}

/**
 * Simulate message queue processing with pmr containers
 */
Statistics benchmark_message_queue_pmr(Options opts, size_t& peak_memory) {
    Timer timer;
    size_t iterations = opts.quick_mode ? 10 : NUM_ITERATIONS;
    
    constexpr size_t NUM_MESSAGES = 200;
    constexpr size_t MSG_BUFFER_SIZE = 128 * 1024;
    
    for (size_t iter = 0; iter < iterations; ++iter) {
        char buffer[MSG_BUFFER_SIZE];
        std::pmr::monotonic_buffer_resource mbr(
            buffer, MSG_BUFFER_SIZE, std::pmr::null_memory_resource());
        
        timer.start();
        
        std::pmr::vector<std::pmr::string> message_queue(&mbr);
        message_queue.reserve(NUM_MESSAGES);
        
        // Enqueue messages
        for (size_t i = 0; i < NUM_MESSAGES; ++i) {
            std::pmr::string msg("Message_" + std::to_string(i) + "_Content_Data", &mbr);
            message_queue.push_back(std::move(msg));
        }
        
        // Process messages
        std::pmr::map<int, std::pmr::string> responses(&mbr);
        for (size_t i = 0; i < message_queue.size(); ++i) {
            std::pmr::string response("Response_to_" + std::string(message_queue[i]), &mbr);
            responses[static_cast<int>(i)] = std::move(response);
        }
        
        // Count processed
        volatile size_t sink = responses.size();
        (void)sink;
        
        timer.stop();
    }
    
    peak_memory = 128 * 1024;
    return Statistics::calculate(timer.measurements());
}

void print_header() {
    std::cout << "=== Mixed Workload Benchmark ===\n";
    std::cout << "Simulating realistic embedded scenarios\n\n";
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

void print_csv_output(const Statistics& sensor_std, const Statistics& sensor_pmr, size_t sensor_mem,
                     const Statistics& msg_std, const Statistics& msg_pmr, size_t msg_mem) {
    std::cout << "benchmark,allocator,mean,min,max,median,stddev,p95,p99,cv_percent,memory_bytes\n";
    
    std::cout << std::fixed << std::setprecision(6);
    
    std::cout << "sensor_collection,std,"
              << sensor_std.mean << "," << sensor_std.min << "," << sensor_std.max << ","
              << sensor_std.median << "," << sensor_std.stddev << "," << sensor_std.p95 << ","
              << sensor_std.p99 << "," << sensor_std.cv << ",0\n";
    
    std::cout << "sensor_collection,pmr,"
              << sensor_pmr.mean << "," << sensor_pmr.min << "," << sensor_pmr.max << ","
              << sensor_pmr.median << "," << sensor_pmr.stddev << "," << sensor_pmr.p95 << ","
              << sensor_pmr.p99 << "," << sensor_pmr.cv << "," << sensor_mem << "\n";
    
    std::cout << "message_queue,std,"
              << msg_std.mean << "," << msg_std.min << "," << msg_std.max << ","
              << msg_std.median << "," << msg_std.stddev << "," << msg_std.p95 << ","
              << msg_std.p99 << "," << msg_std.cv << ",0\n";
    
    std::cout << "message_queue,pmr,"
              << msg_pmr.mean << "," << msg_pmr.min << "," << msg_pmr.max << ","
              << msg_pmr.median << "," << msg_pmr.stddev << "," << msg_pmr.p95 << ","
              << msg_pmr.p99 << "," << msg_pmr.cv << "," << msg_mem << "\n";
}

int main(int argc, char** argv) {
    Options opts;
    opts.parse(argc, argv);
    
    if (!opts.csv_only) {
        print_header();
    }
    
    // Run benchmarks
    size_t sensor_mem = 0, msg_mem = 0;
    
    auto sensor_std = benchmark_sensor_collection_std(opts);
    auto sensor_pmr = benchmark_sensor_collection_pmr(opts, sensor_mem);
    auto msg_std = benchmark_message_queue_std(opts);
    auto msg_pmr = benchmark_message_queue_pmr(opts, msg_mem);
    
    if (opts.csv_only) {
        print_csv_output(sensor_std, sensor_pmr, sensor_mem, msg_std, msg_pmr, msg_mem);
    } else {
        print_results("Sensor Collection (std)", sensor_std);
        print_results("Sensor Collection (pmr)", sensor_pmr, sensor_mem);
        print_results("Message Queue (std)", msg_std);
        print_results("Message Queue (pmr)", msg_pmr, msg_mem);
        
        auto sensor_comp = Comparison::calculate(sensor_std, sensor_pmr, 0, sensor_mem);
        auto msg_comp = Comparison::calculate(msg_std, msg_pmr, 0, msg_mem);
        
        std::cout << "=== Sensor Collection: PMR vs STD ===\n";
        std::cout << sensor_comp.to_string() << "\n\n";
        
        std::cout << "=== Message Queue: PMR vs STD ===\n";
        std::cout << msg_comp.to_string() << "\n\n";
    }
    
    return 0;
}