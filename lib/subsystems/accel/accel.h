#pragma once
#include <Adafruit_Sensor.h>
#include <Arduino.h>
#include <Adafruit_ADXL375.h>
struct AccelData{
    float x;
    float y;
    float z;
    bool isValid = false;
}
class Accel {
    public:
        explicit Accel(unsigned long readIntervalMs=10);

        bool init(uint8_t i2cAddr = 0x53);

        void update(); //non blocking allows sensor to be polled during the loop

        AccelData getData() const {return _data;}
    private:
        Adafruit_ADXL375 _accel;
        AccelData _data;
        unsigned long _lastReadTime = 0;
        unsigned long _readInterval;
};