#pragma once

#include <vector>
#include <algorithm>
#include <cmath>
#include <string>
#include <iomanip>
#include <sstream>

namespace benchmark {

/**
 * Statistical analysis utilities for benchmark results
 */
struct Statistics {
    double min;
    double max;
    double mean;
    double median;
    double stddev;
    double p95;  // 95th percentile
    double p99;  // 99th percentile
    double cv;   // Coefficient of variation (%)
    size_t count;
    double total;
    
    Statistics() : min(0), max(0), mean(0), median(0), stddev(0), 
                   p95(0), p99(0), cv(0), count(0), total(0) {}
    
    /**
     * Calculate statistics from a vector of measurements
     */
    static Statistics calculate(const std::vector<double>& measurements) {
        Statistics stats;
        
        if (measurements.empty()) {
            return stats;
        }
        
        stats.count = measurements.size();
        
        // Calculate min, max, and total
        stats.min = measurements[0];
        stats.max = measurements[0];
        stats.total = 0.0;
        
        for (double m : measurements) {
            if (m < stats.min) stats.min = m;
            if (m > stats.max) stats.max = m;
            stats.total += m;
        }
        
        // Calculate mean
        stats.mean = stats.total / stats.count;
        
        // Calculate median and percentiles
        auto sorted = measurements;
        std::sort(sorted.begin(), sorted.end());
        
        size_t n = sorted.size();
        if (n % 2 == 0) {
            stats.median = (sorted[n/2 - 1] + sorted[n/2]) / 2.0;
        } else {
            stats.median = sorted[n/2];
        }
        
        // Calculate percentiles
        auto percentile = [&sorted](double p) -> double {
            if (sorted.empty()) return 0.0;
            double index = (p / 100.0) * (sorted.size() - 1);
            size_t lower = static_cast<size_t>(index);
            size_t upper = lower + 1;
            
            if (upper >= sorted.size()) {
                return sorted[lower];
            }
            
            double weight = index - lower;
            return sorted[lower] * (1.0 - weight) + sorted[upper] * weight;
        };
        
        stats.p95 = percentile(95.0);
        stats.p99 = percentile(99.0);
        
        // Calculate standard deviation
        if (n >= 2) {
            double variance = 0.0;
            for (double m : measurements) {
                double diff = m - stats.mean;
                variance += diff * diff;
            }
            variance /= (n - 1);
            stats.stddev = std::sqrt(variance);
        }
        
        // Calculate coefficient of variation
        if (stats.mean != 0.0) {
            stats.cv = (stats.stddev / stats.mean) * 100.0;
        }
        
        return stats;
    }
    
    /**
     * Format statistics as a string
     */
    std::string to_string() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2);
        oss << "Count: " << count << "\n";
        oss << "Total: " << total << " µs\n";
        oss << "Mean:  " << mean << " µs\n";
        oss << "Min:   " << min << " µs\n";
        oss << "Max:   " << max << " µs\n";
        oss << "Median: " << median << " µs\n";
        oss << "Stddev: " << stddev << " µs\n";
        oss << "P95:   " << p95 << " µs\n";
        oss << "P99:   " << p99 << " µs\n";
        oss << "CV:    " << cv << " %";
        return oss.str();
    }
    
    /**
     * Format as CSV header
     */
    static std::string csv_header() {
        return "count,total,mean,min,max,median,stddev,p95,p99,cv";
    }
    
    /**
     * Format as CSV values
     */
    std::string to_csv() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(6);
        oss << count << ","
            << total << ","
            << mean << ","
            << min << ","
            << max << ","
            << median << ","
            << stddev << ","
            << p95 << ","
            << p99 << ","
            << cv;
        return oss.str();
    }
};

/**
 * Compare two sets of statistics and calculate improvement ratio
 */
struct Comparison {
    double speedup;           // baseline_mean / test_mean
    double determinism_ratio; // baseline_cv / test_cv
    double memory_ratio;      // baseline_memory / test_memory
    
    static Comparison calculate(const Statistics& baseline, const Statistics& test,
                                size_t baseline_memory = 0, size_t test_memory = 0) {
        Comparison comp;
        
        // Calculate speedup
        if (test.mean > 0) {
            comp.speedup = baseline.mean / test.mean;
        } else {
            comp.speedup = 1.0;
        }
        
        // Calculate determinism improvement (lower CV is better)
        if (test.cv > 0) {
            comp.determinism_ratio = baseline.cv / test.cv;
        } else {
            comp.determinism_ratio = 1.0;
        }
        
        // Calculate memory improvement
        if (test_memory > 0) {
            comp.memory_ratio = static_cast<double>(baseline_memory) / test_memory;
        } else {
            comp.memory_ratio = 1.0;
        }
        
        return comp;
    }
    
    std::string to_string() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2);
        oss << "Speedup:      " << speedup << "x\n";
        oss << "Determinism:  " << determinism_ratio << "x better\n";
        oss << "Memory:       " << memory_ratio << "x less";
        return oss.str();
    }
};

} // namespace benchmark
