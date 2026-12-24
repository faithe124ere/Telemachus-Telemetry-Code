#pragma once
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <Wire.h>
struct BaroData {
    //float temperature; dont need
    //float humidity; dont need
    float pressure;
    bool isValid = false;
};

class Therm 
{
    public:
        explicit Therm(TwoWire& wire = Wire, unsigned long readTimeMs=10);
        bool init(uint8_t i2cAddr); //0x77

        void update();
        BaroData getBaroData() const {return _baroData;};

    private:
    BaroData _baroData;
    Adafruit_BME280 _bme280;
    unsigned long _readInterval;
    unsigned long _lastReadTime;
    TwoWire* _wire = nullptr;
};