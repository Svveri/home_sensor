#include "source.h"
#include <Arduino.h>

AM2302::AM2302_Sensor am2302{20};
double temp = 12.22;
double hum  = 13.33;
double sensor_read = 0;
double pairing_fail = 0;

unsigned long lastTime = 0;
unsigned long timerDelay = 5000;
bool deviceConnected = false;

BLECharacteristic bmeTemperatureCelsiusCharacteristics(
    "cba1d466-344c-4be3-ab3f-189f80dd7518",
    BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
);

BLE2902 bmeTemperatureCelsiusCCCD;

BLECharacteristic bmeHumidityCharacteristics(
    "ca73b3ba-39f6-4ab3-91ae-186dc9577d99",
    BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
);

BLE2902 bmeHumidityCCCD;

// callbacks
void MyServerCallbacks::onConnect(BLEServer* pServer) {
    deviceConnected = true;
}

void MyServerCallbacks::onDisconnect(BLEServer* pServer) {
    deviceConnected = false;
    BLEDevice::startAdvertising();
}

// deep sleep wakeup reason, these wakeup reasons to mysql database?????
void print_wakeup_reason() {
    esp_sleep_wakeup_cause_t wakeup_reason = esp_sleep_get_wakeup_cause();
    switch (wakeup_reason) {
        case ESP_SLEEP_WAKEUP_EXT0:  Serial.println("Wakeup caused by external signal using RTC_IO"); break;
        case ESP_SLEEP_WAKEUP_EXT1:  Serial.println("Wakeup caused by external signal using RTC_CNTL"); break;
        case ESP_SLEEP_WAKEUP_TIMER: Serial.println("Wakeup caused by timer"); break;
        case ESP_SLEEP_WAKEUP_TOUCHPAD: Serial.println("Wakeup caused by touchpad"); break;
        case ESP_SLEEP_WAKEUP_ULP:   Serial.println("Wakeup caused by ULP program"); break;
        default:
            Serial.printf("Wakeup was not caused by deep sleep: %d\n", wakeup_reason);
            break;
    }
}