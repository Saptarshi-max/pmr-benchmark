#pragma once

#include <cstdint>
#include <cstdio>
#include <cstring>

namespace benchmark {

// Common test data structures for all benchmarks

struct SensorData {
    int id;
    double temperature;
    double pressure;
    uint64_t timestamp;
    char label[32];
    
    SensorData() : id(0), temperature(0), pressure(0), timestamp(0) {
        label[0] = '\0';
    }
    
    SensorData(int i, double t, double p) 
        : id(i), temperature(t), pressure(p), timestamp(i * 1000) {
        snprintf(label, sizeof(label), "Sensor_%d", i);
    }
    
    // Prevent compiler optimization
    volatile int sink() const {
        return id + static_cast<int>(temperature) + static_cast<int>(pressure);
    }
};

struct Device {
    int device_id;
    char name[64];
    double calibration_factor;
    uint32_t status_flags;
    int readings_count;
    
    Device() : device_id(0), calibration_factor(1.0), status_flags(0), readings_count(0) {
        name[0] = '\0';
    }
    
    Device(int id, const char* n) 
        : device_id(id), calibration_factor(1.0 + id * 0.01), 
          status_flags(id % 4), readings_count(0) {
        snprintf(name, sizeof(name), "Device_%s_%d", n, id);
    }
    
    volatile int sink() const {
        return device_id + readings_count;
    }
};

struct Message {
    uint32_t id;
    uint32_t priority;
    char payload[128];
    uint64_t timestamp_ms;
    
    Message() : id(0), priority(0), timestamp_ms(0) {
        payload[0] = '\0';
    }
    
    Message(uint32_t msg_id, uint32_t prio, const char* data)
        : id(msg_id), priority(prio), timestamp_ms(msg_id * 100) {
        snprintf(payload, sizeof(payload), "%s_%u", data, msg_id);
    }
    
    volatile int sink() const {
        return id + priority;
    }
};

// Generate test sensor names
inline const char* get_sensor_name(size_t index) {
    static const char* names[] = {
        "Temperature", "Pressure", "Humidity", "Voltage", "Current",
        "Speed", "Acceleration", "Position", "Altitude", "Heading",
        "Pitch", "Roll", "Yaw", "Flow", "Level",
        "Force", "Torque", "Power", "Energy", "Frequency"
    };
    return names[index % (sizeof(names) / sizeof(names[0]))];
}

// Generate test device types
inline const char* get_device_type(size_t index) {
    static const char* types[] = {
        "Motor", "Pump", "Valve", "Sensor", "Controller",
        "Actuator", "Display", "Interface", "Gateway", "Module"
    };
    return types[index % (sizeof(types) / sizeof(types[0]))];
}

} // namespace benchmark