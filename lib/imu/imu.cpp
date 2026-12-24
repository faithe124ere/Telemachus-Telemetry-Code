#include "imu.h"
//#include <Wire.h>
IMU::IMU(TwoWire& wire, unsigned long readIntervalMs)
    : _wire(&wire), _imu(), _readInterval(readIntervalMs) {}
bool IMU::init(uint8_t i2cAddr) {
    
    if(!_imu.begin_I2C(i2cAddr)){
        _data.isValid = false;
        return false;
    }

    // 1. Set Accelerometer to ~225 Hz: 1125 / (1 + 4) = 225 Hz
    _imu.setAccelRateDivisor(4);

    // 2. Set Gyroscope to ~220 Hz: 1100 / (1 + 4) = 220 Hz
    _imu.setGyroRateDivisor(4);

    // 3. Set Magnetometer to its 100 Hz maximum
    _imu.setMagDataRate(AK09916_MAG_DATARATE_100_HZ);
    
    return true;
    
}

void IMU::update(){
    unsigned long now = millis();

    if(now - _lastReadTime < _readInterval) {
        return; // Not time to poll yet
    }
    _lastReadTime = now;

    sensors_event_t accel;
    sensors_event_t gyro;
    sensors_event_t mag;
    sensors_event_t temp;
    if(_imu.getEvent(&accel, &gyro, &temp, &mag)){
        _data.gyro = {gyro.gyro.x,gyro.gyro.y,gyro.gyro.z}; //gyro IS the angular velocity
        _data.accel = {accel.acceleration.x,accel.acceleration.y,accel.acceleration.z};
        _data.mag = {mag.magnetic.x,mag.magnetic.y,mag.magnetic.z};
        _data.isValid = true;
    } else{
        _data.isValid = false;
    }
}
