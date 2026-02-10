#include "source.h"

#define uS_TO_S_FACTOR 1000000ULL  // Conversion factor for micro seconds to seconds; for deep sleep function...
#define TIME_TO_SLEEP 60 // 60 seconds of sleep

#define bleServerName "S_Temp_1" // name of IoT device
#define SERVICE_UUID "91bad492-b950-4226-aa2b-4ede9fa42f59"

void setup() {
  // sensor begin
  am2302.begin();

  print_wakeup_reason();
  esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_S_FACTOR);

  // Create the BLE Device
  BLEDevice::init(bleServerName);

  // Create the BLE Server
  BLEServer *pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  // Create the BLE Service
  BLEService *bmeService = pServer->createService(SERVICE_UUID);

  // Temperature
  bmeService->addCharacteristic(&bmeTemperatureCelsiusCharacteristics);
  bmeTemperatureCelsiusCCCD.setNotifications(true);
  bmeTemperatureCelsiusCharacteristics.addDescriptor(&bmeTemperatureCelsiusCCCD);

  // Humidity
  bmeService->addCharacteristic(&bmeHumidityCharacteristics);
  bmeHumidityCCCD.setNotifications(true);
  bmeHumidityCharacteristics.addDescriptor(&bmeHumidityCCCD);

  // Start the service
  bmeService->start();

  // Start advertising
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  BLEDevice::startAdvertising();
}

void loop() {
  if (deviceConnected) {
  if ((millis() - lastTime) > timerDelay) {
    lastTime = millis(); // quite useless because of delays I think
    auto status = am2302.read(); // create the object for reading
    Serial.println(AM2302::AM2302_Sensor::get_sensorState(status)); // delete? no reason to print in final version
    temp = am2302.get_Temperature() - 0.2; // store the temperature in global variable "temp" type double, -0.2 because of calibration.
    hum = am2302.get_Humidity(); // store the humidity in global variable "hum" type double
    delay(5000); // delay() the code for sending interval
    char temperatureStr[12]; // char to store temperature
    char humidityStr[12]; // char to store humidity
    snprintf(temperatureStr, sizeof(temperatureStr), "%.2f", temp); // change sifeof()? to static 12? more simple?
    snprintf(humidityStr, sizeof(humidityStr), "%.2f", hum);        // same as above
    
    // Set the values and activate notify
    bmeTemperatureCelsiusCharacteristics.setValue((uint8_t*)temperatureStr, strlen(temperatureStr));
    bmeTemperatureCelsiusCharacteristics.notify();
    bmeHumidityCharacteristics.setValue((uint8_t*)humidityStr, strlen(humidityStr));
    bmeHumidityCharacteristics.notify();

    sensor_read++; // iterate the times we read/sent
    
    if(sensor_read>5) { // if read/sent enough times, go to sleep
      sensor_read = 0;
      Serial.flush(); // flush the serial, but we dont print to serial so useless?
      esp_deep_sleep_start(); // start the deep sleep to conserve energy
      }
  }
  }
    else {
      delay(1000); // delay, if we dont have device connected
      pairing_fail++;
      if(pairing_fail > 6)
      {
        pairing_fail = 0;
        Serial.flush();
        esp_deep_sleep_start();
      }
    }
}

