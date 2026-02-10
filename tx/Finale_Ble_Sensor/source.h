#ifndef SOURCE_H
#define SOURCE_H

#include <BLEServer.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <AM2302-Sensor.h>
#include <esp_sleep.h>

extern AM2302::AM2302_Sensor am2302;
extern double temp;
extern double hum;
extern double sensor_read;
extern double pairing_fail;


extern unsigned long lastTime;
extern unsigned long timerDelay;
extern bool deviceConnected;

// BLE characteristics
extern BLECharacteristic bmeTemperatureCelsiusCharacteristics;
extern BLE2902 bmeTemperatureCelsiusCCCD;

extern BLECharacteristic bmeHumidityCharacteristics;
extern BLE2902 bmeHumidityCCCD;

class MyServerCallbacks : public BLEServerCallbacks {
public:
    void onConnect(BLEServer* pServer) override;
    void onDisconnect(BLEServer* pServer) override;
};

void print_wakeup_reason();

#endif