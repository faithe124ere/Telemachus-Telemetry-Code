#pragma once
#include <Adafruit_Sensor.h>
#include <Arduino.h>
#include <Adafruit_ICM20948.h>
#include <Wire.h>
struct Vec3{
    //gyro
    float x;
    float y;
    float z;
};

struct IMUData{
    Vec3 gyro;
    Vec3 mag;
    Vec3 accel;

    uint32_t accel_time_us;
    uint32_t gyro_time_us;
    uint32_t mag_time_us;
    
    bool mag_ready;      // Set true only when new 100Hz mag data arrives
    bool isValid = false;
};

class IMU {
    public:
        explicit IMU(TwoWire& wire = Wire, unsigned long intervalReadMs = 10);

        bool init(uint8_t i2cAddr); //0x69 default i2c addr

        void update();

        IMUData getData() const {return _data;}
    private:
        Adafruit_ICM20948 _imu;
        IMUData _data;
        unsigned long _lastReadTime = 0;
        unsigned long _readInterval;
        TwoWire* _wire = nullptr;
};