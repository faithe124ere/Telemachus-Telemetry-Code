#include "subsystem_headers/imu/imu.h"
IMU::IMU(uint8_t i2caddress, TwoWire& wire, unsigned long readIntervalMs)
    : _i2caddress(i2caddress), _wire(wire), _readIntervalMs(readIntervalMs) {}

bool IMU::begin() {
    // Initialize the IMU here
    _healthy = true;
    return true;
}

bool IMU::end() {
    // Deinitialize the IMU here
    _healthy = false;
    return true;
}

float IMU::getFilteredValue() const {
    return _filteredValue;
}

bool IMU::isHealthy() const {
    return _healthy;
}