#include "accel.h"
// Pass a unique sensor ID (e.g., 12345) to the underlying Adafruit driver
Accel::Accel(TwoWire& wire, unsigned long readIntervalMs)
    : _accel(12345,&wire), _readInterval(readIntervalMs) {}

bool Accel::init(uint8_t i2cAddr) {
    // Attempt to connect to the ADXL375 over default I2C (Wire)
    if (!_accel.begin(i2cAddr)) {
        _data.isValid = false;
        return false;
    }

    // Set sample rate to 100 Hz (ADXL375 shares data rate enums with ADXL343)
    _accel.setDataRate(ADXL343_DATARATE_100_HZ);
    return true;
}

void Accel::update() {
    unsigned long now = millis();
    if (now - _lastReadTime < _readInterval) {
        return; // Not time to poll yet
    }
    _lastReadTime = now;

    sensors_event_t event;
    if (_accel.getEvent(&event)) {
        _data.x = event.acceleration.x;
        _data.y = event.acceleration.y;
        _data.z = event.acceleration.z;
        _data.isValid = true;
    } else {
        _data.isValid = false;
    }
}