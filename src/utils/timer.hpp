#pragma once

#include <chrono>
#include <vector>
#include <algorithm>
#include <cmath>

namespace benchmark {

/**
 * High-resolution timer for performance measurements
 * Uses std::chrono::high_resolution_clock for accurate timing
 */
class Timer {
public:
    using Clock = std::chrono::high_resolution_clock;
    using TimePoint = std::chrono::time_point<Clock>;
    using Duration = std::chrono::nanoseconds;
    
    Timer() { reset(); }
    
    // Reset timer
    void reset() {
        start_time_ = Clock::now();
        measurements_.clear();
    }
    
    // Start a measurement
    void start() {
        start_time_ = Clock::now();
    }
    
    // Stop and record a measurement (returns elapsed microseconds)
    double stop() {
        auto end_time = Clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(
            end_time - start_time_);
        double microseconds = duration.count() / 1000.0;
        measurements_.push_back(microseconds);
        return microseconds;
    }
    
    // Get elapsed time without recording (in microseconds)
    double elapsed() const {
        auto end_time = Clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(
            end_time - start_time_);
        return duration.count() / 1000.0;
    }
    
    // Get all measurements
    const std::vector<double>& measurements() const {
        return measurements_;
    }
    
    // Get total time across all measurements (in microseconds)
    double total() const {
        double sum = 0.0;
        for (double m : measurements_) {
            sum += m;
        }
        return sum;
    }
    
    // Get mean time (in microseconds)
    double mean() const {
        if (measurements_.empty()) return 0.0;
        return total() / measurements_.size();
    }
    
    // Get minimum time (in microseconds)
    double min() const {
        if (measurements_.empty()) return 0.0;
        return *std::min_element(measurements_.begin(), measurements_.end());
    }
    
    // Get maximum time (in microseconds)
    double max() const {
        if (measurements_.empty()) return 0.0;
        return *std::max_element(measurements_.begin(), measurements_.end());
    }
    
    // Get median time (in microseconds)
    double median() const {
        if (measurements_.empty()) return 0.0;
        
        auto sorted = measurements_;
        std::sort(sorted.begin(), sorted.end());
        
        size_t n = sorted.size();
        if (n % 2 == 0) {
            return (sorted[n/2 - 1] + sorted[n/2]) / 2.0;
        } else {
            return sorted[n/2];
        }
    }
    
    // Get percentile (0-100) time (in microseconds)
    double percentile(double p) const {
        if (measurements_.empty()) return 0.0;
        if (p < 0.0) p = 0.0;
        if (p > 100.0) p = 100.0;
        
        auto sorted = measurements_;
        std::sort(sorted.begin(), sorted.end());
        
        double index = (p / 100.0) * (sorted.size() - 1);
        size_t lower = static_cast<size_t>(index);
        size_t upper = lower + 1;
        
        if (upper >= sorted.size()) {
            return sorted[lower];
        }
        
        double weight = index - lower;
        return sorted[lower] * (1.0 - weight) + sorted[upper] * weight;
    }
    
    // Get standard deviation (in microseconds)
    double stddev() const {
        if (measurements_.size() < 2) return 0.0;
        
        double m = mean();
        double variance = 0.0;
        
        for (double measurement : measurements_) {
            double diff = measurement - m;
            variance += diff * diff;
        }
        
        variance /= (measurements_.size() - 1);
        return std::sqrt(variance);
    }
    
    // Get coefficient of variation (percentage)
    double coefficient_of_variation() const {
        double m = mean();
        if (m == 0.0) return 0.0;
        return (stddev() / m) * 100.0;
    }
    
    // Get count of measurements
    size_t count() const {
        return measurements_.size();
    }
    
private:
    TimePoint start_time_;
    std::vector<double> measurements_;
};

} // namespace benchmark
