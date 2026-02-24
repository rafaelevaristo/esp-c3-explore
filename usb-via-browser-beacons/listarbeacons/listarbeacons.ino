#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

int scanTime = 5; // Tempo de scan em segundos
BLEScan* pBLEScan;

// Classe que lida com cada dispositivo encontrado
class MyAdvertisedDeviceCallbacks: public BLEAdvertisedDeviceCallbacks {
    void onResult(BLEAdvertisedDevice advertisedDevice) {
      Serial.print("BLE: ");
      Serial.print(advertisedDevice.getName().c_str());
      Serial.print(" [");
      Serial.print(advertisedDevice.getAddress().toString().c_str());
      Serial.print("] RSSI: ");
      Serial.print(advertisedDevice.getRSSI());
      
      // Adicionando TX Power
      Serial.print(" TX: ");
      if (advertisedDevice.haveTXPower()) Serial.print(advertisedDevice.getTXPower());
      else Serial.print("?");

      // Adicionando Manufacturer Data (em Hexadecimal)
      Serial.print(" DATA: ");
      if (advertisedDevice.haveManufacturerData()) {
        std::string md = advertisedDevice.getManufacturerData();
        for (int i = 0; i < md.length(); i++) {
          char out[3];
          sprintf(out, "%02X", (unsigned char)md[i]);
          Serial.print(out);
        }
      } else {
        Serial.print("None");
      }
      Serial.println();
    }
};

void setup() {
  Serial.begin(115200);
  Serial.println("A iniciar BLE Scanner...");

  BLEDevice::init("");
  pBLEScan = BLEDevice::getScan(); // Cria o scanner
  pBLEScan->setAdvertisedDeviceCallbacks(new MyAdvertisedDeviceCallbacks());
  pBLEScan->setActiveScan(true); // Scan ativo gasta mais energia mas apanha mais dados
  pBLEScan->setInterval(100);
  pBLEScan->setWindow(99); 
}

void loop() {
  Serial.println("--- NOVO SCAN BLE ---");
  pBLEScan->start(scanTime, false);
  pBLEScan->clearResults();   // Limpa memória para o próximo scan
  delay(1000);
}