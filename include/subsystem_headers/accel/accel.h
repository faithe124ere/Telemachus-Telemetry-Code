#pragma once
#include <Adafruit_ADXL375.h>

class Accel {
    public:
        //
        Accel(uint8_t i2caddress, TwoWire& wire = Wire, unsigned long readIntervalMs = 100);
        bool begin();
        bool end();

        float getFilteredValue() const;
        bool isHealthy() const;
    private:
        uint8_t _i2caddress;
        Adafruit_ADXL375 accel;
        TwoWire& _wire;
        unsigned long _readIntervalMs;
        float _filteredValue = 0.0f;
        bool _healthy = false;
};