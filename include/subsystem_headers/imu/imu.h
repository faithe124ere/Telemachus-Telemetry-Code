#pragma once
#include <Adafruit_ICM20948.h>
class IMU {
    public:
        IMU(uint8_t i2caddress, TwoWire& wire = Wire, unsigned long readIntervalMs = 100);
        bool begin();
        bool end();

        float getFilteredValue() const;
        bool isHealthy() const;
        bool init();

    private:
        uint8_t _i2caddress;
        Adafruit_ICM20948 imu;
        TwoWire& _wire;
        unsigned long _readIntervalMs;
        float _filteredValue = 0.0f;
        bool _healthy = false;
};