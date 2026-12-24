#pragma once
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
struct BaroData {
    float temperature;
    float humidity;
    float pressure;
    bool isValid = false;
};

class Therm 
{
    public:
        explicit Therm(unsigned long readTimeMs=10);
        bool init(uint8_t i2cAddr=0x77);

        void update();
        BaroData getBaroData() const {return _baroData;};

    private:
    BaroData _baroData;
    Adafruit_BME280 _bme280;
    unsigned long _readInterval;
    unsigned long _lastReadTime;
};