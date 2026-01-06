#pragma once

#include <cstddef>
#include <new>
#include <atomic>

namespace benchmark {

/**
 * Simple memory tracker to monitor allocations
 * Thread-safe tracking of allocation count and total bytes
 */
class MemoryTracker {
public:
    MemoryTracker() { reset(); }
    
    void reset() {
        allocation_count_.store(0);
        deallocation_count_.store(0);
        current_bytes_.store(0);
        peak_bytes_.store(0);
        total_allocated_bytes_.store(0);
    }
    
    void on_allocate(size_t bytes) {
        allocation_count_.fetch_add(1);
        current_bytes_.fetch_add(bytes);
        total_allocated_bytes_.fetch_add(bytes);
        
        // Update peak if necessary
        size_t current = current_bytes_.load();
        size_t peak = peak_bytes_.load();
        while (current > peak && !peak_bytes_.compare_exchange_weak(peak, current)) {
            // Loop until we successfully update peak or current is no longer > peak
        }
    }
    
    void on_deallocate(size_t bytes) {
        deallocation_count_.fetch_add(1);
        current_bytes_.fetch_sub(bytes);
    }
    
    size_t allocation_count() const {
        return allocation_count_.load();
    }
    
    size_t deallocation_count() const {
        return deallocation_count_.load();
    }
    
    size_t current_bytes() const {
        return current_bytes_.load();
    }
    
    size_t peak_bytes() const {
        return peak_bytes_.load();
    }
    
    size_t total_allocated_bytes() const {
        return total_allocated_bytes_.load();
    }
    
private:
    std::atomic<size_t> allocation_count_;
    std::atomic<size_t> deallocation_count_;
    std::atomic<size_t> current_bytes_;
    std::atomic<size_t> peak_bytes_;
    std::atomic<size_t> total_allocated_bytes_;
};

/**
 * Custom allocator that tracks memory usage
 */
template<typename T>
class TrackingAllocator {
public:
    using value_type = T;
    
    TrackingAllocator(MemoryTracker& tracker) : tracker_(&tracker) {}
    
    template<typename U>
    TrackingAllocator(const TrackingAllocator<U>& other) : tracker_(other.tracker_) {}
    
    T* allocate(size_t n) {
        size_t bytes = n * sizeof(T);
        tracker_->on_allocate(bytes);
        return static_cast<T*>(::operator new(bytes));
    }
    
    void deallocate(T* p, size_t n) {
        size_t bytes = n * sizeof(T);
        tracker_->on_deallocate(bytes);
        ::operator delete(p);
    }
    
    template<typename U>
    bool operator==(const TrackingAllocator<U>& other) const {
        return tracker_ == other.tracker_;
    }
    
    template<typename U>
    bool operator!=(const TrackingAllocator<U>& other) const {
        return !(*this == other);
    }
    
    MemoryTracker* tracker_;
};

/**
 * Custom PMR memory resource that tracks allocations
 */
class TrackingMemoryResource : public std::pmr::memory_resource {
public:
    TrackingMemoryResource(MemoryTracker& tracker, std::pmr::memory_resource* upstream)
        : tracker_(&tracker), upstream_(upstream) {}
    
protected:
    void* do_allocate(size_t bytes, size_t alignment) override {
        tracker_->on_allocate(bytes);
        return upstream_->allocate(bytes, alignment);
    }
    
    void do_deallocate(void* p, size_t bytes, size_t alignment) override {
        tracker_->on_deallocate(bytes);
        upstream_->deallocate(p, bytes, alignment);
    }
    
    bool do_is_equal(const memory_resource& other) const noexcept override {
        return this == &other;
    }
    
private:
    MemoryTracker* tracker_;
    std::pmr::memory_resource* upstream_;
};

} // namespace benchmark
