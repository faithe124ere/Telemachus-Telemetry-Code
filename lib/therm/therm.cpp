#include "therm.h"
Therm::Therm(TwoWire& wire, unsigned long readIntervalMs)
    : _wire(&wire), _bme280(), _readInterval(readIntervalMs) {}

bool Therm::init(uint8_t i2cAddr) {
   
    // Attempt to connect to the temperature sensor over default I2C (Wire)
    if (!_bme280.begin(i2cAddr,_wire)) {
        _baroData.isValid = false;
        
        return false;
    }

    _bme280.setSampling(
  Adafruit_BME280::MODE_NORMAL,     // Continuous measurement
  Adafruit_BME280::SAMPLING_X2,     // Temp: Low oversampling (only needed for pressure compensation)
  Adafruit_BME280::SAMPLING_X16,    // Pressure: Max resolution (~16 cm altitude precision)
  Adafruit_BME280::SAMPLING_NONE,   // Humidity: Disable to drastically speed up sample rate
  Adafruit_BME280::FILTER_X16,      // IIR Filter: Smooths out motor vibration and wind gusts
  Adafruit_BME280::STANDBY_MS_0_5   // Standby: 0.5 ms (fastest possible loop)
);
    return true;
}

void Therm::update() {
    unsigned long now = millis();
    if (now - _lastReadTime < _readInterval) {
        return; // Not time to poll yet
    }
    _lastReadTime = now;

    
    _baroData.pressure = _bme280.readPressure();
}