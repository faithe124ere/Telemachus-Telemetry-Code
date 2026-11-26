#include "subsystem_headers/accel/accel.h"
Accel::Accel(uint8_t i2caddress, TwoWire& wire, unsigned long readIntervalMs):
    _i2caddress(i2caddress),
    _wire(wire),
    _readIntervalMs(readIntervalMs),
    _filteredValue(0.0f),
    _healthy(false) {}

bool Accel::begin() {
    // Initialize the accelerometer here
    _healthy = true;
    return true;
}

bool Accel::end() {
    // Deinitialize the accelerometer here
    _healthy = false;
    return true;
}

float Accel::getFilteredValue() const {
    return _filteredValue;
}

bool Accel::isHealthy() const {
    return _healthy;
}