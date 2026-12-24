#include <Arduino.h>
#include "imu.h"
#include "therm.h"
#include "accel.h"
// put function declarations here:



//IMU imu(Wire, 10);
Therm baro(Wire, 10);
Accel accel(Wire, 10);

//IMUData imu_data;
AccelData accel_data;
BaroData baro_data;

unsigned long lastPrintMs = 0;
const unsigned long PRINT_INTERVAL_MS = 200; // Print 5 times per second
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  pinMode(NEOPIXEL_POWER, OUTPUT);
  digitalWrite(NEOPIXEL_POWER, HIGH); // Power ON the onboard NeoPixel!
  rgbLedWrite(PIN_NEOPIXEL, 0, 50, 0); // Solid Green immediately on boot
  delay(2000); //temporary
  Serial.println("Setup complete");
  Serial.println("Initializing sensors...");
  
  Wire.begin();


  //imu.init(0x69);
  baro.init(0x77);
  accel.init(0x53);
}

void loop() {
  // put your main code here, to run repeatedly:
  //imu.update();
  //Serial.println("hello world");

  rgbLedWrite(PIN_NEOPIXEL, 0, 50, 0); // Green
  
  //Serial.println("heartbeat");
  baro.update();
  accel.update();
  

  if(millis() - lastPrintMs >= PRINT_INTERVAL_MS){
    lastPrintMs = millis();
    //imu_data = imu.getData();
    accel_data = accel.getData();
    baro_data = baro.getBaroData();


    
    //Serial.printf("IMU gyro: %.2f, %.2f, %.2f\n", imu_data.gyro.x, imu_data.gyro.y, imu_data.gyro.z);
    Serial.printf("Accel: %.2f, %.2f, %.2f\n", accel_data.x, accel_data.y, accel_data.z);
    Serial.printf("Barometer: %.2f\n\n", baro_data.pressure);
    
    }
}

// put function definitions here:
